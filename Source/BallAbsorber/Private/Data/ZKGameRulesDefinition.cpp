// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/ZKGameRulesDefinition.h"

#include "EngineUtils.h"

#if WITH_EDITOR
void UZKGameRulesDefinition::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	
	if (!GEditor) return;

	UWorld* World = GEditor->GetEditorWorldContext().World();
	if (!World) return;

	// Refreshing ArenaBounds actor after changing arena radius in Data Asset
	// TODO A bit useless, remove it after implementing radius per difficulty level
	const FName PropertyName = (PropertyChangedEvent.Property != nullptr) ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (PropertyName != GET_MEMBER_NAME_CHECKED(UZKGameRulesDefinition, ArenaRadius))
	{
		return;
	}

	if (!CachedArenaBoundsActor.IsValid())
	{
		for (TActorIterator<AActor> It(World); It; ++It)
		{
			if (It->ActorHasTag("ArenaBounds"))
			{
				CachedArenaBoundsActor = *It;
				break;
			}
		}
	}

	if (CachedArenaBoundsActor.IsValid())
	{
		CachedArenaBoundsActor->RerunConstructionScripts();
		CachedArenaBoundsActor->MarkPackageDirty();
	}
}

#endif
