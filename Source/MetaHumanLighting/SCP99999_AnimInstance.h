// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "SCP99999_AnimInstance.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EMMDBState : uint8
{
	Idle  UMETA(DisplayName = "Idle"),
	Walk  UMETA(DisplayName = "Walk"),
	Turn  UMETA(DisplayName = "Turn")
};

UCLASS()
class METAHUMANLIGHTING_API USCP99999_AnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	USCP99999_AnimInstance();

protected:
	virtual void NativeInitializeAnimation() override; // 애니메이션이 생성되면 호출되는 함수
	virtual void NativeUpdateAnimation(float DeltaSeconds) override; // 프레임마다 호출 함수

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	class ACharacter* Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	class UCharacterMovementComponent* Movement; //Movement Component

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	//FVector Velocity;// Movement에 Velocity 속력을 저장하는 변수

	//UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	//float Speed; // 단순 속도

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float MoveSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float MoveSpeed_Interp; // 보간적용. 속력에 벡터의 2D 구성요소의 길이를 저장하는 변수

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float Angle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	float YawDelta;  // 현재 방향 vs 목표 방향 차이 (−180 ~ +180)
	

	//---------------------------------------------------------------------------
	// 모션매칭 변수

	UPROPERTY(BlueprintReadOnly, Category = "MM")
	EMMDBState DBState = EMMDBState::Idle;

	// Idle=0, Walk=1, Turn=2  (Selector의 Index 핀에 그대로 연결)
	UPROPERTY(BlueprintReadOnly, Category = "MM")
	int32 DBIndex = 0;   

	// 블랙보드에서 목표 위치를 읽기 위한 키 이름 (BT에서 쓰는 Vector 키와 동일해야 함)
	UPROPERTY(EditDefaultsOnly, Category = "MM")
	FName BB_TargetLocationKey = "TargetLocation";

	UPROPERTY(BlueprintReadOnly, Category = "MM")
	FVector TargetLoc = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "MM")
	FVector Velocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "MM")
	float Speed = 0.f;                 // 이동 속도

	UPROPERTY(BlueprintReadOnly, Category = "MM")
	FRotator DesiredRot = FRotator::ZeroRotator;

	// 현재 회전과 목표 회전의 차이(도)
	UPROPERTY(BlueprintReadOnly, Category = "MM")
	float DeltaYaw = 0.f;              


	// 이하면 사실상 정지
	UPROPERTY(EditAnywhere, Category = "MM|Tuning")
	float IdleSpeedThresh = 5.f;       

	// 이 이상이면 Turn 진입
	UPROPERTY(EditAnywhere, Category = "MM|Tuning")
	float TurnEnterAngle = 45.f;       

	// 이 이하이면 Turn 종료
	UPROPERTY(EditAnywhere, Category = "MM|Tuning")
	float TurnExitAngle = 10.f;       

	// 타겟이 너무 가까우면 회전 강요하지 않음
	UPROPERTY(EditAnywhere, Category = "MM|Tuning")
	float TurnDistanceMin = 80.f;      

	// Speed 보간(부드럽게 전환)
	UPROPERTY(EditAnywhere, Category = "MM|Tuning")
	float SpeedInterp = 6.f;           



	
};
