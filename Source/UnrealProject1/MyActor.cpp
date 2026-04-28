#include "MyActor.h"

AMyActor::AMyActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	double TotalDistance = 0;
	int EventCount = 0;

	SetActorLocation(FVector(0, 0, 50));
	for (int i = 0; i < 10; i++)
	{
		TotalDistance += Move(i + 1);
		Turn(i + 1);

		EventCount += TriggerEvent() ? 1 : 0;
	}

	FString Str = FString::Printf(TEXT("총 이동 거리 : %f, 이벤트 발생 횟수 : %d"), TotalDistance, EventCount);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Str);
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

double AMyActor::Move(int num = 0)
{
	FVector Target;
	Target.X = FMath::RandRange(-50.0f, 50.0f);
	Target.Y = FMath::RandRange(-50.0f, 50.0f);
	Target.Z = 0;

	FVector PreLocation = GetActorLocation();

	AddActorWorldOffset(Target);

	FVector CurrentLocation = GetActorLocation();
	if (GEngine)
	{
		FString Str = FString::Printf(TEXT("%d번째 위치 : %s"), num, *CurrentLocation.ToString());
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, Str);
	}
	UE_LOG(LogTemp, Warning, TEXT("%d번째 위치 : %s"), num, *CurrentLocation.ToString());

	return FVector::Dist(PreLocation, CurrentLocation);
}

void AMyActor::Turn(int num = 0)
{
	FRotator DeltaRotation;
	DeltaRotation.Yaw = FMath::RandRange(-180.0f, 180.0f);
	DeltaRotation.Pitch = 0;
	DeltaRotation.Roll = 0;

	AddActorWorldRotation(DeltaRotation);

	FRotator CurrentRotation = GetActorRotation();
	if (GEngine)
	{
		FString Str = FString::Printf(TEXT("%d번째 회전 : %s"), num, *CurrentRotation.ToString());
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, Str);
	}
	UE_LOG(LogTemp, Warning, TEXT("%d번째 회전 : %s"), num, *CurrentRotation.ToString());
}

bool AMyActor::TriggerEvent()
{
	int random = FMath::RandRange(0, 1);
	if (random == 0)
	{
		FString Str = FString::Printf(TEXT("이벤트 발생"));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, Str);
		return true;
	}

	return false;
}
