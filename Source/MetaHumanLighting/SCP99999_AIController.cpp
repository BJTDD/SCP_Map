// Fill out your copyright notice in the Description page of Project Settings.


#include "SCP99999_AIController.h"
#include "Engine/StaticMeshActor.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"

ASCP99999_AIController::ASCP99999_AIController()
{
    PrimaryActorTick.bCanEverTick = false;

    // 블랙보드 컴포넌트 초기화
    BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
    BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviorTreeComponent"));

    // 행동트리 로드
    static ConstructorHelpers::FObjectFinder<UBehaviorTree> BT(TEXT(
        "/Script/AIModule.BehaviorTree'/Game/Blueprints/AI/BT_SCP99999.BT_SCP99999'"));
    if (BT.Succeeded())
    {
        BehaviorTree = BT.Object;
    }

    // 블랙보드 로드
    static ConstructorHelpers::FObjectFinder<UBlackboardData> BB(TEXT(
        "/Script/AIModule.BlackboardData'/Game/Blueprints/AI/BB_SCP99999.BB_SCP99999'"));
    if (BB.Succeeded())
    {
        BlackboardData = BB.Object;
    }
}

void ASCP99999_AIController::BeginPlay()
{
    Super::BeginPlay();

    if (UseBlackboard(BlackboardData, BlackboardComponent))
    {
        if (BehaviorTree)
        {
            RunBehaviorTree(BehaviorTree);
        }
    }

}
