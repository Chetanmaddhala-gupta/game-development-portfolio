#include "SentinelActors.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/StaticMesh.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "EngineUtils.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "HighResScreenshot.h"

ASentinelPlayer::ASentinelPlayer() {
 if (auto* Movement = Cast<UFloatingPawnMovement>(GetMovementComponent())) Movement->MaxSpeed = 550.f;
}
void ASentinelPlayer::SetupPlayerInputComponent(UInputComponent* Input) {
 Super::SetupPlayerInputComponent(Input);
 Input->BindKey(EKeys::E, IE_Pressed, this, &ASentinelPlayer::Interact);
}
float ASentinelPlayer::TakeDamage(float Amount, FDamageEvent const& Event, AController* Instigator, AActor* Causer) {
 if (Health <= 0) return 0.f;
 const float Applied = FMath::Min(Health, FMath::Max(0.f, Amount));
 Health -= Applied;
 if (Health <= 0 && Controller) DisableInput(Cast<APlayerController>(Controller));
 return Applied;
}
void ASentinelPlayer::Interact() {
 if (Health <= 0) return;
 ASentinelBeacon* Nearest = nullptr;
 float Best = FMath::Square(300.f);
 for (TActorIterator<ASentinelBeacon> It(GetWorld()); It; ++It) {
  const float D = FVector::DistSquared(GetActorLocation(), It->GetActorLocation());
  if (!It->bActivated && D < Best) { Nearest = *It; Best = D; }
 }
 if (Nearest) {
  FHitResult Hit; FCollisionQueryParams Params; Params.AddIgnoredActor(this);
  const bool Blocked = GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Nearest->GetActorLocation(), ECC_Visibility, Params);
  if (!Blocked || Hit.GetActor() == Nearest) Nearest->Activate();
 }
}
ASentinelEnemy::ASentinelEnemy() {
 PrimaryActorTick.bCanEverTick = true;
 Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body")); SetRootComponent(Body);
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Mesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
 Body->SetStaticMesh(Mesh.Object); Body->SetWorldScale3D(FVector(1,1,1.5f));
 Body->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void ASentinelEnemy::BeginPlay() {
 Super::BeginPlay();
 // Cache one known player; avoid per-frame actor searches. Sense at 10 Hz, move per frame.
 Target = Cast<ASentinelPlayer>(UGameplayStatics::GetPlayerPawn(this, 0));
 GetWorldTimerManager().SetTimer(SenseTimer, this, &ASentinelEnemy::Sense, .1f, true);
}
void ASentinelEnemy::Sense() {
 if (!Target.IsValid()) Target = Cast<ASentinelPlayer>(UGameplayStatics::GetPlayerPawn(this, 0));
 if (!Target.IsValid() || Target->Health <= 0) { State = bDisabled ? ESentinelState::Disabled : ESentinelState::Idle; return; }
 FHitResult Hit; FCollisionQueryParams Params; Params.AddIgnoredActor(this); Params.AddIgnoredActor(Target.Get());
 const bool Visible = !GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Params);
 State = SelectSentinelState(bDisabled, Visible, FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()),
  DetectRadius, FMath::Max(LoseRadius, DetectRadius), AttackRadius, State);
}
void ASentinelEnemy::Tick(float Dt) {
 Super::Tick(Dt);
 if (!Target.IsValid() || Target->Health <= 0 || bDisabled) return;
 const FVector Offset = Target->GetActorLocation() - GetActorLocation();
 if (State == ESentinelState::Chase) {
  // Swept movement prevents tunnelling. This open-arena sample does not perform pathfinding.
  const float Step = FMath::Min(MoveSpeed * Dt, FMath::Max(0.f, Offset.Size2D() - AttackRadius));
  AddActorWorldOffset(Offset.GetSafeNormal2D() * Step, true);
 } else if (State == ESentinelState::Attack && GetWorld()->GetTimeSeconds() >= NextAttack) {
  Sense(); // Recheck range and visibility immediately before applying damage.
  if (State == ESentinelState::Attack) {
   UGameplayStatics::ApplyDamage(Target.Get(), 10.f, nullptr, this, nullptr);
   NextAttack = GetWorld()->GetTimeSeconds() + 1.f;
  }
 }
}
void ASentinelEnemy::Disable() { bDisabled = true; State = ESentinelState::Disabled; SetActorTickEnabled(false); GetWorldTimerManager().ClearTimer(SenseTimer); }
void ASentinelEnemy::EndPlay(const EEndPlayReason::Type Reason) { GetWorldTimerManager().ClearTimer(SenseTimer); Super::EndPlay(Reason); }
ASentinelBeacon::ASentinelBeacon() {
 auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Beacon")); SetRootComponent(Mesh);
 static ConstructorHelpers::FObjectFinder<UStaticMesh> Shape(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
 Mesh->SetStaticMesh(Shape.Object); Mesh->SetWorldScale3D(FVector(.7f,.7f,2.f));
 Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
}
void ASentinelBeacon::Activate() {
 if (bActivated) return;
 bActivated = true;
 for (TActorIterator<ASentinelEnemy> It(GetWorld()); It; ++It) It->Disable();
}
void ASentinelHUD::DrawHUD() {
 Super::DrawHUD();
 auto* Player = Cast<ASentinelPlayer>(GetOwningPawn());
 DrawText(TEXT("SENTINEL ARENA / C++ GAMEPLAY STUDY"), FLinearColor::White, 40, 35, nullptr, 1.7f);
 DrawText(TEXT("WASD: move  |  Mouse: look  |  E: activate nearby beacon  |  Esc: exit"), FLinearColor::White, 40, 78, nullptr, 1.1f);
 DrawText(TEXT("Reach the cylinder beacon and disable the sentinel. Space / C: rise / descend."), FLinearColor(.5f,.9f,1.f), 40, 105, nullptr, 1.1f);
 if (Player) DrawText(FString::Printf(TEXT("HEALTH  %.0f"), Player->Health), FLinearColor(1,.75f,.2f), 40, 150, nullptr, 1.5f);
 for (TActorIterator<ASentinelEnemy> It(GetWorld()); It; ++It) {
  const TCHAR* Name = It->State == ESentinelState::Disabled ? TEXT("DISABLED - BEACON ACTIVATED") : It->State == ESentinelState::Attack ? TEXT("ATTACK") : It->State == ESentinelState::Chase ? TEXT("CHASE") : TEXT("IDLE");
  DrawText(FString(TEXT("SENTINEL  ")) + Name, FLinearColor(.5f,1,.7f), 40, 185, nullptr, 1.3f);
 }
 if (Player && Player->Health <= 0) DrawText(TEXT("DEFEATED - restart the session to retry"), FLinearColor::Red, 40, 230, nullptr, 1.5f);
 DrawText(TEXT("AI-assisted portfolio sample / Unreal Engine 5.4 / Engine primitive geometry"), FLinearColor(.8f,.8f,.8f), 40, 660, nullptr, 1.f);
}
ASentinelGameMode::ASentinelGameMode() { DefaultPawnClass = ASentinelPlayer::StaticClass(); HUDClass = ASentinelHUD::StaticClass(); }
void ASentinelGameMode::BeginPlay() {
 Super::BeginPlay();
 auto* Mesh = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
 auto* Floor = GetWorld()->SpawnActor<AActor>(FVector(0,0,-75), FRotator::ZeroRotator);
 auto* Ground = NewObject<UStaticMeshComponent>(Floor); Floor->SetRootComponent(Ground); Ground->RegisterComponent();
 Ground->SetStaticMesh(Mesh); Ground->SetWorldScale3D(FVector(60,60,.5f)); Ground->SetCollisionProfileName(TEXT("BlockAll"));
 Ground->SetWorldLocation(FVector(0,0,-75));
 GetWorld()->SpawnActor<ADirectionalLight>(FVector(0,0,800), FRotator(-45,-30,0));
 GetWorld()->SpawnActor<ASkyLight>();
 GetWorld()->SpawnActor<ASentinelEnemy>(FVector(1200,0,50), FRotator::ZeroRotator);
 GetWorld()->SpawnActor<ASentinelBeacon>(FVector(650,400,50), FRotator::ZeroRotator);
 if (FParse::Param(FCommandLine::Get(), TEXT("PortfolioCapture"))) {
  FTimerHandle Capture; GetWorldTimerManager().SetTimer(Capture, [](){ FScreenshotRequest::RequestScreenshot(TEXT("SentinelArena.png"), false, false); }, 3.f, false);
  FTimerHandle Quit; GetWorldTimerManager().SetTimer(Quit, [](){ FPlatformMisc::RequestExit(false); }, 6.f, false);
 }
}
