#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "BIACombatComponent.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBIAWeaponClearanceTest,"BloodAndIron.Combat.WeaponClearance",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FBIAWeaponClearanceTest::RunTest(const FString&){UBIACombatComponent* C=NewObject<UBIACombatComponent>();TestEqual(TEXT("Long Guandao is obstructed in a narrow inn"),C->GetWeaponClearance(TEXT("Guandao"),TEXT("Narrow Inn")),0.f);TestEqual(TEXT("Short Zhan Ma Dao clears the narrow inn"),C->GetWeaponClearance(TEXT("Zhan Ma Dao"),TEXT("Narrow Inn")),1.f);return true;}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBIASectOrdinanceTest,"BloodAndIron.World.SectOrdinances",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FBIASectOrdinanceTest::RunTest(const FString&){UBIACombatComponent*C=NewObject<UBIACombatComponent>();C->Fighter.Gender=EBIGender::Male;TestTrue(TEXT("Male may join Shaolin"),C->CanJoinSect(TEXT("Shaolin")));TestFalse(TEXT("Male may not join Mount Emei"),C->CanJoinSect(TEXT("Mount Emei")));C->Fighter.Gender=EBIGender::Female;TestTrue(TEXT("Female may join Kun Dao Nunnery"),C->CanJoinSect(TEXT("Wudang Kun Dao Nunnery")));TestTrue(TEXT("Quanzhen is co-ed"),C->CanJoinSect(TEXT("Quanzhen")));return true;}
#endif
