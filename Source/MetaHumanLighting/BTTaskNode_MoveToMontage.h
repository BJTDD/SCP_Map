// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"

#include "BTTaskNode_MoveToMontage.generated.h"

/**
 * 
 */
UCLASS()
class METAHUMANLIGHTING_API UBTTaskNode_MoveToMontage : public UBTTaskNode
{
	GENERATED_BODY()
	

public:
    UBTTaskNode_MoveToMontage();

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector TargetLocationKey;

    UPROPERTY(EditAnywhere, Category = "Montage")
    UAnimMontage* WalkLoopMontage; // 루트모션 포함 + Loop

    UPROPERTY(EditAnywhere, Category = "Params")
    float AcceptanceRadius = 120.f;

    // 이동 중 목표 방향과의 각도 오차가 커지면 재정렬을 위해 실패 처리 → 다시 턴 Task로
    UPROPERTY(EditAnywhere, Category = "Params")
    float ReAlignYawThresholdDeg = 30.f;

    UPROPERTY(EditAnywhere, Category = "Params")
    float MaxDuration = 20.f; // 안전 타임아웃

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
    virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
    bool bStarted = false;
    float StartTime = 0.f;
    TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
    UPROPERTY() UAnimInstance* AnimInst = nullptr;
};
