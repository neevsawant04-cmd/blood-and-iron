#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BIAWorldScenery.generated.h"

class UBoxComponent;
class UInstancedStaticMeshComponent;
class UStaticMesh;

UCLASS()
class BLOODANDIRON_API ABIAWorldScenery : public AActor
{
    GENERATED_BODY()
public:
    ABIAWorldScenery();
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<UBoxComponent> Ground;
    UPROPERTY() TMap<int32, TObjectPtr<UInstancedStaticMeshComponent>> Groups;
    UPROPERTY() TArray<TObjectPtr<UStaticMesh>> Shapes;
    void Piece(int32 Shape, int32 Color, FVector Position, FVector Size,
               FRotator Rotation = FRotator::ZeroRotator);
    void Hall(FVector Origin, float Yaw);
    void Bamboo(FVector Base, FRandomStream& Random);
};
