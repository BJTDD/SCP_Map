// BTTask_MoveToByMontage.cpp
#include "BTTaskNode_MoveToMontage.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"

UBTTaskNode_MoveToMontage::UBTTaskNode_MoveToMontage()
{
    NodeName = TEXT("Move To (RootMotion Montage)");
    bNotifyTick = true;
}

EBTNodeResult::Type UBTTaskNode_MoveToMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    CachedOwnerComp = &OwnerComp;

    AAIController* AICon = OwnerComp.GetAIOwner();
    if (!AICon) return EBTNodeResult::Failed;

    ACharacter* Char = Cast<ACharacter>(AICon->GetPawn());
    if (!Char) return EBTNodeResult::Failed;

    if (!WalkLoopMontage) return EBTNodeResult::Failed;

    AnimInst = Char->GetMesh() ? Char->GetMesh()->GetAnimInstance() : nullptr;
    if (!AnimInst) return EBTNodeResult::Failed;

    // 루프 걷기 몽타주 시작
    AnimInst->Montage_Play(WalkLoopMontage);

    StartTime = Char->GetWorld()->GetTimeSeconds();
    bStarted = true;

    // 화면 디버그 출력
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Green, TEXT("MoveToMontage: ExecuteTask 시작, 걷기 몽타주 재생"));


    return EBTNodeResult::InProgress;
}

void UBTTaskNode_MoveToMontage::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
    if (!bStarted || !AnimInst) 
    { 
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 11.f, FColor::Red, TEXT("MoveToMontage: AnimInst 없음 → 실패"));
        FinishLatentTask(OwnerComp, EBTNodeResult::Failed); return; 
    }

    AAIController* AICon = OwnerComp.GetAIOwner();
    ACharacter* Char = AICon ? Cast<ACharacter>(AICon->GetPawn()) : nullptr;
    if (!Char) { FinishLatentTask(OwnerComp, EBTNodeResult::Failed); return; }

    UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
    if (!BB) { FinishLatentTask(OwnerComp, EBTNodeResult::Failed); return; }

    const FVector TargetLoc = BB->GetValueAsVector(TargetLocationKey.SelectedKeyName);
    const FVector MyLoc = Char->GetActorLocation();
    const float   Dist = FVector::Dist(MyLoc, TargetLoc);


    // 도착
    if (Dist <= AcceptanceRadius)
    {
        AnimInst->Montage_Stop(0.8f, WalkLoopMontage);
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Cyan, TEXT("MoveToMontage: 목표 지점 도착!"));
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }


    const FRotator CurrentRot = Char->GetActorRotation();

    // 이렇게 수정  캐릭터가 도착지점에서 몸이 앞으로 기울어짐
    FVector Direction = TargetLoc - MyLoc;
    Direction.Z = 0;  // Z 차이 무시!
    const FRotator TargetRot = Direction.Rotation();

    const float    YawDelta = UKismetMathLibrary::NormalizedDeltaRotator(CurrentRot, TargetRot).Yaw;

    if (FMath::Abs(YawDelta) > ReAlignYawThresholdDeg)
    {
        // 걷기 중지 → 실패로 종료 → 바로 이전 노드(턴)로 넘어가 재정렬
        AnimInst->Montage_Stop(0.8f, WalkLoopMontage);
        FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
        return;
    }

    //// 타임아웃 방지
    //const float Now = Char->GetWorld()->GetTimeSeconds();
    //if (Now - StartTime > MaxDuration)
    //{
    //    AnimInst->Montage_Stop(0.8f, WalkLoopMontage);
    //    if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 12.f, FColor::Red, TEXT("MoveToMontage: 시간 초과 → 실패"));
    //    FinishLatentTask(OwnerComp, EBTNodeResult::Succeeded);
    //    return;
    //}

    // 디버그 라인으로 경로 표시
    DrawDebugLine(Char->GetWorld(), MyLoc + FVector(0.f, 0.f, 50.f), TargetLoc, FColor::Purple, false, -1.f, 0, 2.f);


    // 약간의 회전 보간으로 루트모션 진행 방향 보조
    Char->SetActorRotation( FMath::RInterpTo(CurrentRot, TargetRot, DeltaSeconds, 2.0f) );
}

EBTNodeResult::Type UBTTaskNode_MoveToMontage::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    if (AnimInst && WalkLoopMontage)
    {
        AnimInst->Montage_Stop(0.8f, WalkLoopMontage);
    }
    return EBTNodeResult::Aborted;
}
