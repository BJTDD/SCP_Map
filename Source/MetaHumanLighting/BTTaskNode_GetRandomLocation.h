// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTaskNode_GetRandomLocation.generated.h"

/**
 * 
 */
UCLASS()
class METAHUMANLIGHTING_API UBTTaskNode_GetRandomLocation : public UBTTaskNode
{
	GENERATED_BODY()

public:
    UBTTaskNode_GetRandomLocation();

    UPROPERTY(EditAnywhere, Category = "AI")
    float SearchRadius = 800.f;

    UPROPERTY(EditAnywhere, Category = "Blackboard")
    FBlackboardKeySelector TargetLocationKey;

    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
};
