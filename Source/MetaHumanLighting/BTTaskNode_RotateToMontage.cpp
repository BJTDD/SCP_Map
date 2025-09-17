// BTTask_RotateToFaceTargetMontage.cpp
#include "BTTaskNode_RotateToMontage.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

UBTTaskNode_RotateToMontage::UBTTaskNode_RotateToMontage()
{
    NodeName = TEXT("Rotate To Face Target (Montage)");
}

EBTNodeResult::Type UBTTaskNode_RotateToMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    CachedOwnerComp = &OwnerComp;

    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    APawn* Pawn = AICon->GetPawn();
    ACharacter* Char = Cast<ACharacter>(Pawn);
    if (!Char) return EBTNodeResult::Failed;

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    const FVector TargetLoc = BB->GetValueAsVector(TargetLocationKey.SelectedKeyName);
    const FVector MyLoc = Char->GetActorLocation();

    // Z 차이 무시 (수평면에서만 계산)
    FVector Direction = TargetLoc - MyLoc;
    Direction.Z = 0;
    Direction.Normalize();

    const FRotator CurrentRot = Char->GetActorRotation();
    const FRotator TargetRot = (TargetLoc - MyLoc).Rotation();


    // 올바른 각도 차이 계산 (목표 - 현재)
    float YawDelta = FMath::FindDeltaAngleDegrees(CurrentRot.Yaw, TargetRot.Yaw);

    // 디버그
    UE_LOG(LogTemp, Warning, TEXT("Rotate : %.1f° → %.1f° (Diff: %.1f°)"),
        CurrentRot.Yaw, TargetRot.Yaw, YawDelta);

    // 작은 각도
    if (FMath::Abs(YawDelta) < StartTurnThresholdDeg)
    {
        // 즉시 정확한 각도로 설정
        Char->SetActorRotation(FRotator(0, TargetRot.Yaw, 0));
        return EBTNodeResult::Succeeded;
    }


    AnimInst = Char->GetMesh() ? Char->GetMesh()->GetAnimInstance() : nullptr;
    if (!AnimInst) return EBTNodeResult::Failed;

    // 어떤 몽타주를 돌릴지 선택
    if (YawDelta >= Turn180ThresholdDeg && TurnRight180)        PlayingMontage = TurnRight180;
    else if (YawDelta > Turn90ThresholdDeg && TurnRight90)      PlayingMontage = TurnRight90;
    else if (YawDelta <= -Turn180ThresholdDeg && TurnLeft180)   PlayingMontage = TurnLeft180;
    else if (YawDelta < -Turn90ThresholdDeg && TurnLeft90)      PlayingMontage = TurnLeft90;

    if (!PlayingMontage)
    {
        // 적절한 몽타주가 없으면 그냥 성공 처리(회전 스킵)
        return EBTNodeResult::Succeeded;
    }

    // 델리게이트 바인드 후 재생
    AnimInst->OnMontageEnded.AddDynamic(this, &UBTTaskNode_RotateToMontage::HandleMontageEnded);
    AnimInst->Montage_Play(PlayingMontage);

    return EBTNodeResult::InProgress;
}

void UBTTaskNode_RotateToMontage::HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
    if (!CachedOwnerComp.IsValid()) return;

    // 현재 태스크에서 재생한 몽타주만 처리
    if (Montage == PlayingMontage)
    {

        AnimInst->OnMontageEnded.RemoveDynamic(this, &UBTTaskNode_RotateToMontage::HandleMontageEnded);
        PlayingMontage = nullptr;
        FinishLatentTask(*CachedOwnerComp.Get(), bInterrupted ? EBTNodeResult::Failed : EBTNodeResult::Succeeded);
    }
}

void UBTTaskNode_RotateToMontage::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
    if (AnimInst)
    {
        AnimInst->OnMontageEnded.RemoveDynamic(this, &UBTTaskNode_RotateToMontage::HandleMontageEnded);
    }
    PlayingMontage = nullptr;
}

EBTNodeResult::Type UBTTaskNode_RotateToMontage::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (AnimInst && PlayingMontage)
    {
        AnimInst->Montage_Stop(0.8f, PlayingMontage);
        AnimInst->OnMontageEnded.RemoveDynamic(this, &UBTTaskNode_RotateToMontage::HandleMontageEnded);
    }
    PlayingMontage = nullptr;
    return EBTNodeResult::Aborted;
}
