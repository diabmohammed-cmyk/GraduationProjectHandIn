#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Systems/ResourceConversionSystem/DataAssets/ConversionData.h"
#include "Systems/ResourceConversionSystem/DataAssets/RecipeArrayDataAsset.h"
#include "Systems/ResourceConversionSystem/Enums/ContentType.h"
#include "Systems/ResourceConversionSystem/Enums/ResourceType.h"
#include "Systems/ResourceConversionSystem/Structs/ResourceConversionEntry.h"
#include "ResourceConverterSubsystem.generated.h"
class UContainerObject;
struct FResourceAmount;

USTRUCT(BlueprintType)
struct FRecipe
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FResourcePercentageAsData> RecipeResourceData;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	EResourceType ResultingResource = EResourceType::None;

	FRecipe() = default;
		
	FRecipe(UBaseRecipeData* RecipeData)
	{
		RecipeResourceData = RecipeData->RecipeResourceData;
		ResultingResource = RecipeData->ResultingResource;
	}
	
	FRecipe(TArray<FResourcePercentageAsData> InRecipeResourceData, EResourceType InResultingResource)
	{
		RecipeResourceData = InRecipeResourceData;
		ResultingResource = InResultingResource;
	}

	FORCEINLINE bool operator==(const FRecipe& Other) const
	{
		return this->ResultingResource == Other.ResultingResource &&
			   this->RecipeResourceData == Other.RecipeResourceData;
	}

	FORCEINLINE bool operator!=(const FRecipe& Other) const
	{
		bool ReturnBool = !(*this == Other);
		return ReturnBool;
	}
};

USTRUCT(BlueprintType)
struct FResourcePercentageAsContent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EResourceType ResourceType = EResourceType::CoffeeBeans;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CurrentPercentage = 0.0f;

	FResourcePercentageAsContent() = default;
	FResourcePercentageAsContent(EResourceType InResourceType, float CurrentVolume, float MaxVolume)
	{
		ResourceType = InResourceType;
		CurrentPercentage = CurrentVolume/MaxVolume;
	}
};

UCLASS()
class COFFEESHOPGAME_API UResourceConverterSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	//Methods --> Setup
	// core
	UFUNCTION(BlueprintCallable)
	void InitSubsystem(URecipeArrayDataAsset* InAvailableRecipes, URecipeArrayDataAsset* PreDiscoveredRecipes, 
		UConversionData* InGrindConversionData, UConversionData* InCoffeeMachineConversionData);
	
	// recipe
	UFUNCTION()
	void InitRecipe(URecipeArrayDataAsset* InAvailableRecipes, URecipeArrayDataAsset* PreDiscoveredRecipes);

	// grind
	UFUNCTION()
	void InitGrindConversionData(UConversionData* GrindConversionData);
	
	UFUNCTION()
	void InitCoffeeMachineConversionData(UConversionData* CoffeeMachineConversionData);


	//Methods --> Try Convert
	UFUNCTION(BlueprintCallable)
	EContentType FindContentTypeFromRecipe(const TArray<FResourceAmount> ContentAsAmountsToConvert);
	
	UFUNCTION(BlueprintCallable)
	bool TryConvertFromRecipe(TArray<FResourceAmount>& ContentAsAmountsToConvert);

	UFUNCTION(BlueprintCallable)
	bool TryMoveContentAndGrind(float AmountToMove, UContainerObject* ContainerA, UContainerObject* ContainerB);

	UFUNCTION(BlueprintCallable)
	void TryGrindContent(UContainerObject* Container);


	//Methods --> Public Helpers
	UFUNCTION(BlueprintCallable)
	EResourceType TryGetGrindConversionOutputResource(EResourceType InputResourceType);
	
	UFUNCTION(BlueprintCallable)
	EResourceType TryGetCoffeeMachineConversionOutputResource(EResourceType InputResourceType);
	
	
	//Methods --> Discovery
	UFUNCTION(BlueprintCallable)
	void DiscoverRecipe(UBaseRecipeData* Data);
	

	//Methods --> Miscellanious
	UFUNCTION(BlueprintCallable)
	bool TryMoveContent(float AmountToMove, UContainerObject* ContainerA, UContainerObject* ContainerB);
	
	UFUNCTION(BlueprintCallable)
	EContentType GetRandomAvailableContentType();

	

protected:
	//Variables --> Recipe
	UPROPERTY(BlueprintReadOnly)
	URecipeArrayDataAsset* AvailableRecipesData;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<UBaseRecipeData*> DiscoveredRecipes;

	UPROPERTY(BlueprintReadOnly)
	TArray<FRecipe> WhuRecipes;

	UPROPERTY(BlueprintReadOnly) //this is what we use to compare content
	TArray<FRecipe> BrokenDownRecipes;

	UPROPERTY(BlueprintReadOnly)
	TArray<EResourceType> BaseIngredients;

	
	//Variables --> Conversions
	UPROPERTY()
	TArray<FResourceConversionEntry> AvailableGrindConversions;
	
	UPROPERTY()
	EResourceType GrindDefaultOutput = EResourceType::DubiousResource;
	
	UPROPERTY()
	TArray<FResourceConversionEntry> AvailableCoffeeMachineConversions;
	
	UPROPERTY()
	EResourceType CoffeeMachineDefaultOutput = EResourceType::DubiousResource;


	
	//Methods --> Recipe Helpers
	UFUNCTION(BlueprintCallable)
	EContentType ResourceTypeToContentType(EResourceType InResourceType);
	
	UFUNCTION(BlueprintCallable)
	bool FindEquivalentRecipeResource(TArray<FResourcePercentageAsContent> ContentToCompare, EResourceType& ResultResource);
	
	UFUNCTION()
	bool Coincide(TArray<FResourcePercentageAsContent> ContentToCompare, FRecipe RecipeToCompare);
	
	UFUNCTION()
	FRecipe BreakDownRecipe(FRecipe InRecipe);

	UFUNCTION()
	TArray<FResourcePercentageAsContent> BreakDownContent(TArray<FResourcePercentageAsContent> Content);
};
