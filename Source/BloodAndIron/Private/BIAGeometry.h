#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"

namespace BIAGeometry
{
    inline UStaticMesh* Shape(const TCHAR* Name)
    {
        return LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Engine/BasicShapes/%s.%s"), Name, Name));
    }

    inline UMaterialInstanceDynamic* Color(UObject* Owner, const FLinearColor& Tint)
    {
        UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr,
            TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        if (!Base) return nullptr;
        UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(Base, Owner);
        Material->SetVectorParameterValue(TEXT("Color"), Tint);
        return Material;
    }

    inline UStaticMeshComponent* Part(AActor* Owner, USceneComponent* Parent,
        UStaticMesh* Mesh, UMaterialInterface* Material, FVector Location, FVector Scale,
        FRotator Rotation = FRotator::ZeroRotator)
    {
        UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(Owner);
        Part->SetupAttachment(Parent);
        Part->SetStaticMesh(Mesh);
        if (Material) Part->SetMaterial(0, Material);
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeRotation(Rotation);
        Part->SetRelativeScale3D(Scale);
        Part->RegisterComponent();
        return Part;
    }

    inline USceneComponent* Pivot(AActor* Owner, USceneComponent* Parent, FVector Location)
    {
        USceneComponent* Pivot = NewObject<USceneComponent>(Owner);
        Pivot->SetupAttachment(Parent);
        Pivot->SetRelativeLocation(Location);
        Pivot->RegisterComponent();
        return Pivot;
    }
}
