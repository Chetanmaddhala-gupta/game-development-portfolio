#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/DefaultPawn.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "SentinelRules.h"
#include "SentinelActors.generated.h"

UCLASS()
class SENTINELARENA_API ASentinelPlayer : public ADefaultPawn {
 GENERATED_BODY()
public:
 ASentinelPlayer();
 UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health") float Health = 100.f;
 virtual float TakeDamage(float Amount, struct FDamageEvent const& Event,
  AController* Instigator, AActor* Causer) override;
 virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
 void Interact();
};

UCLASS(Blueprintable)
class SENTINELARENA_API ASentinelEnemy : public AActor {
 GENERATED_BODY()
public:
 ASentinelEnemy();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 virtual void EndPlay(const EEndPlayReason::Type Reason) override;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sentinel", meta=(ClampMin="1")) float DetectRadius = 1800.f;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sentinel", meta=(ClampMin="1")) float LoseRadius = 2200.f;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sentinel", meta=(ClampMin="1")) float AttackRadius = 160.f;
 UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sentinel", meta=(ClampMin="0")) float MoveSpeed = 200.f;
 UFUNCTION(BlueprintCallable, Category="Sentinel") void Disable();
 ESentinelState State = ESentinelState::Idle;
 bool bDisabled = false;
private:
 UPROPERTY() class UStaticMeshComponent* Body;
 TWeakObjectPtr<ASentinelPlayer> Target;
 FTimerHandle SenseTimer;
 double NextAttack = 0;
 void Sense();
};

UCLASS()
class SENTINELARENA_API ASentinelBeacon : public AActor {
 GENERATED_BODY()
public:
 ASentinelBeacon();
 UFUNCTION(BlueprintCallable, Category="Interaction") void Activate();
 bool bActivated = false;
};

UCLASS()
class SENTINELARENA_API ASentinelHUD : public AHUD {
 GENERATED_BODY()
public: virtual void DrawHUD() override;
};

UCLASS()
class SENTINELARENA_API ASentinelGameMode : public AGameModeBase {
 GENERATED_BODY()
public:
 ASentinelGameMode();
 virtual void BeginPlay() override;
};
