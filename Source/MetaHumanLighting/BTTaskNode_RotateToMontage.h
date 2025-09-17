// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Animation/AnimInstance.h"

#include "BTTaskNode_RotateToMontage.generated.h"

/**
 * 
 */
UCLASS()
class METAHUMANLIGHTING_API UBTTaskNode_RotateToMontage : public UBTTaskNode
{
	GENERATED_BODY()

public:
    UBTTaskNode_RotateToMontage();

    // 블랙보드의 목표 위치
    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector TargetLocationKey;

    // 턴 몽타주
    UPROPERTY(EditAnywhere, Category = "Montage")
    UAnimMontage* TurnLeft90;

    UPROPERTY(EditAnywhere, Category = "Montage")
    UAnimMontage* TurnRight90;

    UPROPERTY(EditAnywhere, Category = "Montage")
    UAnimMontage* TurnLeft180;

    UPROPERTY(EditAnywhere, Category = "Montage")
    UAnimMontage* TurnRight180;

    // 턴 시작 임계값
    UPROPERTY(EditAnywhere, Category = "Params")
    float StartTurnThresholdDeg = 45.f;

    // 90/180 분기 임계값
    UPROPERTY(EditAnywhere, Category = "Params")
    float Turn90ThresholdDeg = 45.f;

    UPROPERTY(EditAnywhere, Category = "Params")
    float Turn180ThresholdDeg = 135.f;

protected:
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
    virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
    virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

private:
    TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
    UPROPERTY() UAnimInstance* AnimInst = nullptr;
    UPROPERTY() UAnimMontage* PlayingMontage = nullptr;

    UFUNCTION()
    void HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted);
	
};
