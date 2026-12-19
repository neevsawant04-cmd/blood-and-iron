#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BIASimulation.h"
#include "BIACharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class USceneComponent;

UCLASS()
class BLOODANDIRON_API ABIACharacter : public ACharacter
{
    GENERATED_BODY()
public:
    ABIACharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    bool bTrainingPartner = false;
    float GetMovementEnergy() const { return MovementEnergy; }
    const BaiState& GetSimulation() const { return Simulation; }
    const FString& GetMessage() const { return Message; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY() TObjectPtr<USpringArmComponent> CameraArm;
    UPROPERTY() TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY() TObjectPtr<USceneComponent> VisualRoot;
    UPROPERTY() TObjectPtr<USceneComponent> LeftArm;
    UPROPERTY() TObjectPtr<USceneComponent> RightArm;
    UPROPERTY() TObjectPtr<USceneComponent> LeftLeg;
    UPROPERTY() TObjectPtr<USceneComponent> RightLeg;
    BaiState Simulation{};
    float MovementEnergy = 100.f;
    float WalkPhase = 0.f;
    float DodgeTime = 0.f;
    float GestureTime = 0.f;
    FString Message = TEXT("Explore the courtyard and approach the practice partner.");
    void CreateVisuals();
    void Forward(float Value);
    void Right(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Dodge();
    void SprintStart();
    void SprintStop();
    void Practice();
    void Guard();
    void Focus();
    void PracticeAction(int32 Action);
};
