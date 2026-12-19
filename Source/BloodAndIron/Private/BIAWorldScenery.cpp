#include "BIAWorldScenery.h"
#include "BIAGeometry.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SkyAtmosphereComponent.h"

namespace
{
    enum EShape { Cube, Sphere, Cylinder, Cone };
    enum ETint { Stone, StoneLight, Timber, Roof, Gold, Leaf, Stem, Water, Mountain, Mist, Red, Soil };
    const FLinearColor Tints[] = {
        { .22f, .25f, .25f }, { .32f, .34f, .31f }, { .19f, .075f, .035f },
        { .035f, .12f, .13f }, { .62f, .36f, .10f }, { .12f, .31f, .12f },
        { .24f, .37f, .12f }, { .055f, .23f, .27f }, { .15f, .22f, .20f },
        { .29f, .34f, .31f }, { .43f, .07f, .035f }, { .18f, .17f, .10f }
    };
}

ABIAWorldScenery::ABIAWorldScenery()
{
    USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(Root);
    Ground = CreateDefaultSubobject<UBoxComponent>(TEXT("CourtyardGround"));
    Ground->SetupAttachment(Root);
    Ground->SetRelativeLocation(FVector(0, 0, -50));
    Ground->SetBoxExtent(FVector(4800, 4800, 50));
    Ground->SetCollisionProfileName(TEXT("BlockAll"));
    USkyAtmosphereComponent* Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("Atmosphere"));
    Atmosphere->SetupAttachment(Root);
}

void ABIAWorldScenery::Piece(int32 Shape, int32 Color, FVector Position, FVector Size, FRotator Rotation)
{
    const int32 Key = Shape * 100 + Color;
    UInstancedStaticMeshComponent* Group = Groups.FindRef(Key);
    if (!Group)
    {
        Group = NewObject<UInstancedStaticMeshComponent>(this);
        Group->SetupAttachment(GetRootComponent());
        Group->SetStaticMesh(Shapes[Shape]);
        if (UMaterialInstanceDynamic* Material = BIAGeometry::Color(this, Tints[Color]))
            Group->SetMaterial(0, Material);
        Group->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Group->RegisterComponent();
        Groups.Add(Key, Group);
    }
    Group->AddInstance(FTransform(Rotation, Position, Size / 100.f));
}

void ABIAWorldScenery::Hall(FVector Origin, float Yaw)
{
    const FRotator Facing(0, Yaw, 0);
    auto Add = [&](int32 Shape, int32 Color, FVector P, FVector S, FRotator R = FRotator::ZeroRotator)
    {
        Piece(Shape, Color, Origin + Facing.RotateVector(P), S, (Facing.Quaternion() * R.Quaternion()).Rotator());
    };
    Add(Cube, Stone, FVector(0, 0, 35), FVector(1500, 1050, 70));
    Add(Cube, StoneLight, FVector(0, 0, 78), FVector(1440, 990, 20));
    for (int32 X = -600; X <= 600; X += 300)
        for (int32 Y : {-400, 400})
        {
            Add(Cylinder, Timber, FVector(X, Y, 270), FVector(48, 48, 390));
            Add(Cylinder, Gold, FVector(X, Y, 105), FVector(60, 60, 28));
        }
    Add(Cube, Timber, FVector(0, 0, 455), FVector(1470, 960, 65));
    for (int32 Tier = 0; Tier < 2; ++Tier)
    {
        const float Z = 515 + Tier * 175;
        const float X = 820 - Tier * 230;
        const float Y = 560 - Tier * 180;
        Add(Cube, Roof, FVector(0, 0, Z), FVector(X * 1.85f, Y * 1.85f, 38));
        Add(Cube, Roof, FVector(0, Y * .55f, Z + 42), FVector(X * 1.8f, Y * .9f, 32), FRotator(-22, 0, 0));
        Add(Cube, Roof, FVector(0, -Y * .55f, Z + 42), FVector(X * 1.8f, Y * .9f, 32), FRotator(22, 0, 0));
        Add(Cube, Roof, FVector(X * .55f, 0, Z + 42), FVector(X * .9f, Y * 1.8f, 32), FRotator(22, 0, 0));
        Add(Cube, Roof, FVector(-X * .55f, 0, Z + 42), FVector(X * .9f, Y * 1.8f, 32), FRotator(-22, 0, 0));
    }
    Add(Cube, Gold, FVector(0, 0, 755), FVector(720, 30, 35));
}

void ABIAWorldScenery::Bamboo(FVector Base, FRandomStream& Random)
{
    const float Height = Random.FRandRange(500, 950);
    const FRotator Lean(Random.FRandRange(-5, 5), Random.FRandRange(0, 360), 0);
    Piece(Cylinder, Stem, Base + FVector(0, 0, Height * .5f), FVector(19, 19, Height), Lean);
    for (int32 N = 1; N < 5; ++N)
        Piece(Cylinder, Leaf, Base + FVector(0, 0, Height * N / 5), FVector(24, 24, 10), Lean);
    for (int32 N = 0; N < 4; ++N)
        Piece(Sphere, Leaf, Base + FVector(Random.FRandRange(-95, 95), Random.FRandRange(-95, 95),
              Height * Random.FRandRange(.75f, 1.0f)),
              FVector(145, 48, 30), FRotator(15, Random.FRandRange(0, 360), 0));
}

void ABIAWorldScenery::BeginPlay()
{
    Super::BeginPlay();
    Shapes = { BIAGeometry::Shape(TEXT("Cube")), BIAGeometry::Shape(TEXT("Sphere")),
               BIAGeometry::Shape(TEXT("Cylinder")), BIAGeometry::Shape(TEXT("Cone")) };
    for (UStaticMesh* Mesh : Shapes) if (!Mesh) return;
    FRandomStream Random(7149);
    Piece(Cube, Soil, FVector(0, 0, -150), FVector(42000, 42000, 180));
    for (int32 X = -12; X < 12; ++X)
        for (int32 Y = -12; Y < 12; ++Y)
            Piece(Cube, Random.RandRange(0, 4) == 0 ? StoneLight : Stone,
                FVector(X * 400 + 200, Y * 400 + 200, -8), FVector(396, 396, 16));
    for (int32 Side : {-1, 1})
    {
        Piece(Cube, Timber, FVector(0, Side * 4780, 145), FVector(9600, 65, 290));
        Piece(Cube, Roof, FVector(0, Side * 4780, 300), FVector(9700, 130, 45));
        Piece(Cube, Timber, FVector(Side * 4780, 0, 145), FVector(65, 9600, 290));
        Piece(Cube, Roof, FVector(Side * 4780, 0, 300), FVector(130, 9700, 45));
        for (int32 X = -4400; X <= 4400; X += 550)
            Piece(Cylinder, Gold, FVector(X, Side * 4740, 145), FVector(45, 45, 290));
    }
    Hall(FVector(3900, 0, 0), 180);
    Hall(FVector(-1500, 3600, 0), -90);
    Hall(FVector(-1500, -3600, 0), 90);
    for (int32 Side : {-1, 1})
    {
        Piece(Cube, Water, FVector(800, Side * 2750, 5), FVector(2300, 1050, 18));
        for (int32 I = 0; I < 7; ++I)
            Piece(Cylinder, StoneLight, FVector(-200 + I * 310, Side * 2750, 20), FVector(130, 130, 30));
        for (int32 X = -4000; X < 4000; X += 520)
        {
            Piece(Cylinder, Timber, FVector(X, Side * 1850, 75), FVector(30, 30, 150));
            Piece(Sphere, Gold, FVector(X, Side * 1850, 165), FVector(75, 75, 90));
            Piece(Cylinder, Roof, FVector(X, Side * 1850, 210), FVector(95, 95, 25));
        }
    }
    for (int32 I = 0; I < 190; ++I)
    {
        const float Angle = Random.FRandRange(0, 2 * PI);
        const float Radius = Random.FRandRange(6200, 10500);
        Bamboo(FVector(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, -60), Random);
    }
    for (int32 I = 0; I < 40; ++I)
    {
        const float Angle = 2 * PI * I / 40;
        const float Radius = Random.FRandRange(15000, 22000);
        const float Height = Random.FRandRange(4800, 10000);
        const FVector P(FMath::Cos(Angle) * Radius, FMath::Sin(Angle) * Radius, -300);
        Piece(Cone, Mountain, P + FVector(0, 0, Height * .38f),
            FVector(Random.FRandRange(4500, 7500), Random.FRandRange(4500, 7500), Height));
        Piece(Sphere, Mist, P + FVector(0, 0, 200), FVector(5400, 4800, 1100));
    }
}
