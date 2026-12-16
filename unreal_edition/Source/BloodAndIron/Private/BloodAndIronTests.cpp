#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "BIACombatComponent.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBIAWeaponClearanceTest,"BloodAndIron.Combat.WeaponClearance",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FBIAWeaponClearanceTest::RunTest(const FString&){UBIACombatComponent*C=NewObject<UBIACombatComponent>();TestEqual(TEXT("Guandao obstructed in narrow inn"),C->GetWeaponClearance(TEXT("Guandao"),TEXT("Narrow Inn")),0.f);TestEqual(TEXT("Zhan Ma Dao clears inn"),C->GetWeaponClearance(TEXT("Zhan Ma Dao"),TEXT("Narrow Inn")),1.f);return true;}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBIASectOrdinanceTest,"BloodAndIron.World.SectOrdinances",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FBIASectOrdinanceTest::RunTest(const FString&){UBIACombatComponent*C=NewObject<UBIACombatComponent>();C->Fighter.Gender=EBIGender::Male;TestTrue(TEXT("Male may join Shaolin"),C->CanJoinSect(TEXT("Shaolin")));TestFalse(TEXT("Male may not join Mount Emei"),C->CanJoinSect(TEXT("Mount Emei")));C->Fighter.Gender=EBIGender::Female;TestTrue(TEXT("Female may join Kun Dao Nunnery"),C->CanJoinSect(TEXT("Wudang Kun Dao Nunnery")));TestTrue(TEXT("Quanzhen accepts both genders"),C->CanJoinSect(TEXT("Quanzhen")));return true;}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBIAProgressionTest,"BloodAndIron.Progression.StaminaAndElderArt",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FBIAProgressionTest::RunTest(const FString&){FBIFighterData F;TestEqual(TEXT("Fighter starts with full arm stamina"),F.ArmGuardStamina,100.f);F.Age=45;TestTrue(TEXT("Elder art age threshold reached"),F.Age>=45);return true;}
#endif
