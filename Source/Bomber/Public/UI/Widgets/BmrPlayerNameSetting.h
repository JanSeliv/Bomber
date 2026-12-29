// Copyright (c) Yevhenii Selivanov.

#pragma once

#include "UI/SettingSubWidget.h"

#include "BmrPlayerNameSetting.generated.h"

/** Edits the local player's nickname as case-sensitive text. */
UCLASS()
class BOMBER_API UBmrPlayerNameSetting final : public USettingCustomWidget
{
	GENERATED_BODY()

protected:
	virtual void OnAddSetting(const FSettingsPicker& Setting) override;
	virtual void ApplyTheme_Implementation() override;

private:
	UFUNCTION()
	FText GetPlayerNameText();

	UFUNCTION()
	void OnPlayerNameEdited(const FText& Text);

	UPROPERTY(Transient)
	TObjectPtr<class UEditableTextBox> NameInput = nullptr;

	FText CachedPlayerNameText;
	int32 MaxCharactersNumber = 0;
};
