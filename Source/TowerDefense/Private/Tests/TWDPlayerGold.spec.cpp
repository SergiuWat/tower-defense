#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Player/TWDPlayerState.h"
#include "Tests/AutomationCommon.h"

BEGIN_DEFINE_SPEC(FTWDPlayerGoldSpec, "TowerDefense.Player.Gold", EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)
    TUniquePtr<FTestWorldWrapper> WorldFixture;
    TWeakObjectPtr<ATWDPlayerState> PlayerState;
END_DEFINE_SPEC(FTWDPlayerGoldSpec)

void FTWDPlayerGoldSpec::Define()
{
    Describe("Player gold", [this]()
        {
            BeforeEach([this]()
                {
                    WorldFixture = MakeUnique<FTestWorldWrapper>();

                    if (!TestTrue(TEXT("Test world was created"), WorldFixture->CreateTestWorld(EWorldType::Game)))
                    {
                        return;
                    }

                    PlayerState = WorldFixture->GetTestWorld()->SpawnActor<ATWDPlayerState>();
                    TestNotNull(TEXT("PlayerState was spawned"), PlayerState.Get());
                });

            It("should add the gold reward to the current balance", [this]()
                {
                    if (!PlayerState.IsValid()) return;

                    const int32 GoldBefore = PlayerState->GetGold();
                    PlayerState->AddGold(10);

                    TestEqual(TEXT("Balance after reward"), PlayerState->GetGold(), GoldBefore + 10);
                });

            It("should allow spending the exact balance", [this]()
                {
                    if (!PlayerState.IsValid()) return;

                    PlayerState->AddGold(30);
                    const bool bPurchaseSucceeded = PlayerState->TrySpendGold(30);

                    TestTrue(TEXT("Purchase succeeds"), bPurchaseSucceeded);
                    TestEqual(TEXT("Remaining gold"), PlayerState->GetGold(), 0);
                });

            It("should reject an unaffordable purchase and preserve the balance", [this]()
                {
                    if (!PlayerState.IsValid()) return;

                    PlayerState->AddGold(10);
                    const bool bPurchaseSucceeded = PlayerState->TrySpendGold(11);

                    TestFalse(TEXT("Purchase is rejected"), bPurchaseSucceeded);
                    TestEqual(TEXT("Gold after rejected purchase"), PlayerState->GetGold(), 10);
                });

            AfterEach([this]()
                {
                    PlayerState.Reset();
                    WorldFixture.Reset();
                });
        });
}

#endif // WITH_DEV_AUTOMATION_TESTS