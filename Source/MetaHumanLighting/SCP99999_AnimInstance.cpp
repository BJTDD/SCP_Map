// Fill out your copyright notice in the Description page of Project Settings.

#include "SCP99999_AnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "KismetAnimationLibrary.h"
#include "Animation/AnimSequence.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

USCP99999_AnimInstance::USCP99999_AnimInstance()
{
	UAnimSequence* WalkAnim = LoadObject<UAnimSequence>(nullptr, TEXT("/Script/Engine.AnimSequence'/Game/Animations/Zombie_Anims/walk/Zombie_Walk_01_Forward.Zombie_Walk_01_Forward'"));
	if (!WalkAnim)
	{
		UE_LOG(LogTemp, Error, TEXT("애니메이션을 찾을 수 없음!"));
		return;
	}

	// 애니메이션 전체 길이(초)
	const float AnimLength = WalkAnim->GetPlayLength();

	// 시작 위치(루트모션)
	FTransform StartTransform = WalkAnim->ExtractRootMotion(0.f, 0.01f, true);

	// 끝 위치(루트모션)
	FTransform EndTransform = WalkAnim->ExtractRootMotion(0.f, AnimLength, true);

	// 루트 본 이동 거리(cm)
	const float Distance = (EndTransform.GetLocation() - StartTransform.GetLocation()).Size();

	// 실제 애니메이션 속도(cm/s)
	const float AnimSpeed = Distance / AnimLength;

	UE_LOG(LogTemp, Warning, TEXT("Root Motion Animation Speed: %.2f cm/s (Distance %.2f cm / AnimLength %.2f Second)"), AnimSpeed, Distance, AnimLength);
}

void USCP99999_AnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Owner = Cast<ACharacter>(GetOwningActor());
	if (Owner)
	{
		Movement = Owner->GetCharacterMovement();
	}
}

void USCP99999_AnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (Movement)
	{
		Velocity = Movement->Velocity;
		MoveSpeed = Velocity.Size();
		MoveSpeed_Interp = FMath::FInterpTo(MoveSpeed, Velocity.Size(), DeltaSeconds, 5.f);

		

		// Angle = UAnimInstance::CalculateDirection(Velocity, Owner->GetActorRotation());
		Angle = UKismetAnimationLibrary::CalculateDirection(Velocity, Owner->GetActorRotation());

		// 캐릭터와 카메라의 회전값의 차이를 정규화 계산
		// 기준 방향: 캐릭터의 현재회전, 목표방향: 플레이어가 컨트롤하는 방향(카메라 방향)
		FRotator DeltaRotator = UKismetMathLibrary::NormalizedDeltaRotator
		(
			Owner->GetActorRotation(),
			Owner->GetControlRotation()
		);

		YawDelta = DeltaRotator.Yaw;


		// 1) 이동 속도/방향 업데이트
		Velocity = Movement ? Movement->Velocity : FVector::ZeroVector;
		Speed = FMath::FInterpTo(Speed, Velocity.Size(), DeltaSeconds, SpeedInterp);

		// 2) 블랙보드에서 TargetLocation 읽기 (AI일 때만)
		AAIController* AICon = Cast<AAIController>(Owner->GetController());
		if (AICon)
		{
			UBlackboardComponent* BB = AICon->GetBlackboardComponent();
			if (BB)
			{
				TargetLoc = BB->GetValueAsVector(BB_TargetLocationKey);
			}
		}

		// 3) Desired Rotation & DeltaYaw 계산
		const FVector MyLoc = Owner->GetActorLocation();
		const float   DistToTarget = FVector::Dist2D(MyLoc, TargetLoc);
		if (DistToTarget > TurnDistanceMin) // 너무 가까우면 굳이 회전 비추
		{
			DesiredRot = UKismetMathLibrary::FindLookAtRotation(MyLoc, TargetLoc);
		}
		else
		{
			DesiredRot = Owner->GetActorRotation(); // 가까우면 현재 방향 유지
		}
		DeltaYaw = UKismetMathLibrary::NormalizedDeltaRotator(
			Owner->GetActorRotation(), DesiredRot).Yaw;

		// 4) 상태 결정(히스테리시스 적용)
		switch (DBState)
		{
		case EMMDBState::Turn:
			// 턴 상태 유지 조건 완화: 각도 충분히 줄어들면 종료
			if (FMath::Abs(DeltaYaw) <= TurnExitAngle)
			{
				DBState = (Speed > IdleSpeedThresh) ? EMMDBState::Walk : EMMDBState::Idle;
			}
			break;

		case EMMDBState::Walk:
			// 걷는 중인데 거의 멈췄거나, 크게 다른 방향이라면 Turn/Idle로
			if (Speed <= IdleSpeedThresh)
			{
				// 정지에 가깝고 회전 필요 → Turn, 아니면 Idle
				DBState = (FMath::Abs(DeltaYaw) >= TurnEnterAngle)
					? EMMDBState::Turn : EMMDBState::Idle;
			}
			else if (FMath::Abs(DeltaYaw) >= TurnEnterAngle && DistToTarget > TurnDistanceMin)
			{
				// 이동 중이지만 목표 방향과 큰 차이가 나면 제자리 회전 먼저
				DBState = EMMDBState::Turn;
			}
			break;

		case EMMDBState::Idle:
		default:
			if (Speed > IdleSpeedThresh)
			{
				// 움직이기 시작 → Walk
				DBState = EMMDBState::Walk;
			}
			else if (FMath::Abs(DeltaYaw) >= TurnEnterAngle && DistToTarget > TurnDistanceMin)
			{
				// 멈춘 상태에서 방향 차이가 크면 Turn
				DBState = EMMDBState::Turn;
			}
			break;
		}

		// 5) DBIndex 매핑 (Selector Index 핀으로 보냄)
		switch (DBState)
		{
		case EMMDBState::Idle: DBIndex = 0; break;
		case EMMDBState::Walk: DBIndex = 1; break;
		case EMMDBState::Turn: DBIndex = 2; break;
		}
	


	}
}