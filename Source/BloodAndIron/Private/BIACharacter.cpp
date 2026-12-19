#include "BIACharacter.h"
#include "BIAGeometry.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"

ABIACharacter::ABIACharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(34.f, 92.f);
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0, 540, 0);
    GetCharacterMovement()->MaxWalkSpeed = 360.f;
    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(GetRootComponent());
    CameraArm->SetRelativeLocation(FVector(0, 0, 65));
    CameraArm->TargetArmLength = 410.f;
    CameraArm->bUsePawnControlRotation = true;
    CameraArm->bEnableCameraLag = true;
    CameraArm->CameraLagSpeed = 12.f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void ABIACharacter::BeginPlay()
{
    Super::BeginPlay();
    bai_start(&Simulation, 12345u);
    CreateVisuals();
}

void ABIACharacter::CreateVisuals()
{
    using namespace BIAGeometry;
    UStaticMesh* Sphere = Shape(TEXT("Sphere"));
    UStaticMesh* Cylinder = Shape(TEXT("Cylinder"));
    UMaterialInstanceDynamic* Cloth = Color(this, bTrainingPartner
        ? FLinearColor(0.34f, 0.11f, 0.08f) : FLinearColor(0.09f, 0.24f, 0.27f));
    UMaterialInstanceDynamic* Dark = Color(this, FLinearColor(0.045f, 0.055f, 0.065f));
    UMaterialInstanceDynamic* Skin = Color(this, FLinearColor(0.68f, 0.39f, 0.23f));
    UMaterialInstanceDynamic* Trim = Color(this, FLinearColor(0.66f, 0.39f, 0.11f));
    VisualRoot = Pivot(this, GetCapsuleComponent(), FVector(0, 0, -90));
    Part(this, VisualRoot, Cylinder, Cloth, FVector(0, 0, 116), FVector(.34f, .52f, .58f));
    Part(this, VisualRoot, Sphere, Cloth, FVector(0, 0, 86), FVector(.35f, .46f, .29f));
    Part(this, VisualRoot, Cylinder, Trim, FVector(0, 0, 94), FVector(.37f, .49f, .07f));
    Part(this, VisualRoot, Cylinder, Skin, FVector(0, 0, 148), FVector(.12f, .12f, .15f));
    Part(this, VisualRoot, Sphere, Skin, FVector(1, 0, 164), FVector(.27f, .27f, .32f));
    Part(this, VisualRoot, Sphere, Dark, FVector(-2, 0, 176), FVector(.29f, .29f, .17f));
    Part(this, VisualRoot, Sphere, Dark, FVector(-6, 0, 186), FVector(.13f, .13f, .13f));
    for (int32 Side : {-1, 1})
    {
        USceneComponent* Arm = Pivot(this, VisualRoot, FVector(0, Side * 25, 137));
        Part(this, Arm, Cylinder, Cloth, FVector(0, 0, -15), FVector(.15f, .15f, .31f));
        Part(this, Arm, Cylinder, Dark, FVector(0, 0, -39), FVector(.12f, .12f, .21f));
        Part(this, Arm, Sphere, Skin, FVector(0, 0, -52), FVector(.13f, .13f, .16f));
        USceneComponent* Leg = Pivot(this, VisualRoot, FVector(0, Side * 12, 86));
        Part(this, Leg, Cylinder, Dark, FVector(0, 0, -20), FVector(.19f, .19f, .41f));
        Part(this, Leg, Cylinder, Cloth, FVector(0, 0, -59), FVector(.15f, .15f, .39f));
        Part(this, Leg, Sphere, Dark, FVector(6, 0, -81), FVector(.29f, .16f, .14f));
        if (Side < 0) { LeftArm = Arm; LeftLeg = Leg; }
        else { RightArm = Arm; RightLeg = Leg; }
    }
}

void ABIACharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const float Speed = GetVelocity().Size2D();
    WalkPhase += DeltaSeconds * (2.f + Speed * .035f);
    DodgeTime = FMath::Max(0.f, DodgeTime - DeltaSeconds);
    GestureTime = FMath::Max(0.f, GestureTime - DeltaSeconds);
    if (DodgeTime <= 0.f)
        MovementEnergy = FMath::Min(100.f, MovementEnergy + DeltaSeconds * 17.f);
    const float Swing = FMath::Sin(WalkPhase) * FMath::Clamp(Speed / 360.f, 0.f, 1.f) * 34.f;
    const float Gesture = GestureTime > 0 ? 42.f * FMath::Sin(GestureTime / .4f * PI) : 0.f;
    if (LeftArm) LeftArm->SetRelativeRotation(FRotator(-Swing - Gesture, 0, 0));
    if (RightArm) RightArm->SetRelativeRotation(FRotator(Swing - Gesture, 0, 0));
    if (LeftLeg) LeftLeg->SetRelativeRotation(FRotator(Swing, 0, 0));
    if (RightLeg) RightLeg->SetRelativeRotation(FRotator(-Swing, 0, 0));
    if (VisualRoot) VisualRoot->SetRelativeRotation(FRotator(0, 0, DodgeTime > 0 ? -22.f : 0.f));
}

void ABIACharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("MoveForward"), this, &ABIACharacter::Forward);
    Input->BindAxis(TEXT("MoveRight"), this, &ABIACharacter::Right);
    Input->BindAxis(TEXT("Turn"), this, &ABIACharacter::Turn);
    Input->BindAxis(TEXT("LookUp"), this, &ABIACharacter::LookUp);
    Input->BindAction(TEXT("Dodge"), IE_Pressed, this, &ABIACharacter::Dodge);
    Input->BindAction(TEXT("Sprint"), IE_Pressed, this, &ABIACharacter::SprintStart);
    Input->BindAction(TEXT("Sprint"), IE_Released, this, &ABIACharacter::SprintStop);
    Input->BindAction(TEXT("Practice"), IE_Pressed, this, &ABIACharacter::Practice);
    Input->BindAction(TEXT("Guard"), IE_Pressed, this, &ABIACharacter::Guard);
    Input->BindAction(TEXT("Focus"), IE_Pressed, this, &ABIACharacter::Focus);
}

void ABIACharacter::Forward(float Value)
{
    if (!Controller || Value == 0) return;
    const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::X), Value);
}
void ABIACharacter::Right(float Value)
{
    if (!Controller || Value == 0) return;
    const FRotator Yaw(0, Controller->GetControlRotation().Yaw, 0);
    AddMovementInput(FRotationMatrix(Yaw).GetUnitAxis(EAxis::Y), Value);
}
void ABIACharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ABIACharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void ABIACharacter::SprintStart() { GetCharacterMovement()->MaxWalkSpeed = 620.f; }
void ABIACharacter::SprintStop() { GetCharacterMovement()->MaxWalkSpeed = 360.f; }
void ABIACharacter::Dodge()
{
    if (MovementEnergy < 25.f || DodgeTime > 0.f || GetCharacterMovement()->IsFalling()) return;
    FVector Direction = GetLastMovementInputVector().GetSafeNormal2D();
    if (Direction.IsNearlyZero()) Direction = GetActorForwardVector();
    LaunchCharacter(Direction * 850.f, true, false);
    MovementEnergy -= 25.f;
    DodgeTime = .32f;
}
void ABIACharacter::Practice() { PracticeAction(0); }
void ABIACharacter::Guard() { PracticeAction(1); }
void ABIACharacter::Focus() { PracticeAction(2); }
void ABIACharacter::PracticeAction(int32 Action)
{
    if (GestureTime > 0.f) return;
    bool Nearby = false;
    for (TActorIterator<ABIACharacter> It(GetWorld()); It; ++It)
        if (It->bTrainingPartner && FVector::DistSquared2D(It->GetActorLocation(), GetActorLocation()) < FMath::Square(380.f))
            Nearby = true;
    if (!Nearby) { Message = TEXT("Move closer to the practice partner."); return; }
    if (Simulation.status != 0) bai_next_round(&Simulation);
    const int32 Result = bai_step(&Simulation, Action);
    if (Result < 0) { Message = TEXT("Recover with Guard before practicing again."); return; }
    GestureTime = .4f;
    Message = Simulation.status == 1 ? TEXT("Practice complete. Continue to the next round.") :
        Simulation.status == 2 ? TEXT("Round ended. Practice again to retry.") : TEXT("Practice action recorded.");
}
