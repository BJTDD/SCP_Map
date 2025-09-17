// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTaskNode_GetRandomLocation.h"
#include "SCP99999_AIController.h"
#include "SCP99999.h"
#include "NavigationSystem.h"

UBTTaskNode_GetRandomLocation::UBTTaskNode_GetRandomLocation()
{
    NodeName = "GetRandomLocation";
}

EBTNodeResult::Type UBTTaskNode_GetRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    Super::ExecuteTask(OwnerComp, NodeMemory);

    APawn* AIPawn = OwnerComp.GetAIOwner()->GetPawn();
    if (!AIPawn) return EBTNodeResult::Failed;

    /*ASCP99999* SCP99999 = Cast<ASCP99999>(OwnerComp.GetAIOwner()->GetCharacter());
    if (!SCP99999) return EBTNodeResult::Failed;*/

    UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
    if (!NavSys) return EBTNodeResult::Failed;

    ASCP99999_AIController* AIController = Cast<ASCP99999_AIController>(OwnerComp.GetAIOwner());
    if (!AIController) return EBTNodeResult::Failed;

    UBlackboardComponent* BB = AIController->GetBlackboardComponent();
    if (!BB) return EBTNodeResult::Failed;

    FNavLocation RandomPoint;
    bool bFound = NavSys->GetRandomReachablePointInRadius(
        AIPawn->GetActorLocation(),
        SearchRadius,
        RandomPoint
    );

    if (bFound)
    {
        OwnerComp.GetBlackboardComponent()->SetValueAsVector(TargetLocationKey.SelectedKeyName, RandomPoint.Location);

        // 디버그 표시 추가
#if ENABLE_DRAW_DEBUG

// 1. 목표 지점에 구체 표시
        //DrawDebugSphere(
        //    GetWorld(),
        //    RandomPoint.Location,
        //    50.0f,           // 반경
        //    12,              // 세그먼트
        //    FColor::Red,     // 색상
        //    false,           // 영구 표시 여부
        //    10.0f,           // 지속 시간
        //    0,               // Depth Priority
        //    2.0f             // 선 두께
        //);

        // 2. 수직 기둥 표시 (더 잘 보이게)
        DrawDebugLine(
            GetWorld(),
            RandomPoint.Location,
            RandomPoint.Location + FVector(0, 0, 300.0f),
            FColor::Red,
            false,
            10.0f,
            0,
            5.0f
        );

        // 3. 바닥에 원 표시
        DrawDebugCircle(
            GetWorld(),
            RandomPoint.Location,
            100.0f,          // 반경
            32,              // 세그먼트
            FColor::Red,
            false,
            10.0f,
            0,
            5.0f,
            FVector(0, 1, 0),  // Y축 (앞)
            FVector(1, 0, 0),  // X축 (오른쪽)
            false
        );

        // 4. 텍스트 표시
        DrawDebugString(
            GetWorld(),
            RandomPoint.Location + FVector(0, 0, 350.0f),
            TEXT("TARGET"),
            nullptr,
            FColor::White,
            10.0f,
            true,           // 그림자
            1.5f            // 폰트 크기
        );

        // 5. 현재 위치에서 목표까지 선
        DrawDebugDirectionalArrow(
            GetWorld(),
            AIPawn->GetActorLocation()+ FVector(0.f, 0.f, 50.f),
            RandomPoint.Location,
            120.0f,         // 화살표 크기
            FColor::Yellow,
            false,
            10.0f,
            0,
            3.0f
        );

#endif

        // 로그도 추가
        UE_LOG(LogTemp, Warning, TEXT("New Target Created: %s"), *RandomPoint.Location.ToString());
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
                FString::Printf(TEXT("Target: X=%.1f, Y=%.1f, Z=%.1f"),
                    RandomPoint.Location.X,
                    RandomPoint.Location.Y,
                    RandomPoint.Location.Z));
        }

        return EBTNodeResult::Succeeded;
    }

    return EBTNodeResult::Failed;
}