// Copyright (c) Yevhenii Selivanov.

#include "UI/Widgets/BmrPlayerNameSetting.h"

#include "Data/SettingsDataAsset.h"
#include "GameFramework/BmrPlayerState.h"
#include "UI/SettingsWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/EditableTextBox.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Engine/Texture.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(BmrPlayerNameSetting)

void UBmrPlayerNameSetting::OnAddSetting(const FSettingsPicker& Setting)
{
	MaxCharactersNumber = Setting.UserInput.MaxCharactersNumber;
	SizeBoxWidget = WidgetTree->ConstructWidget<USizeBox>();
	WidgetTree->RootWidget = SizeBoxWidget;
	UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
	SizeBoxWidget->SetContent(Row);
	CaptionWidget = WidgetTree->ConstructWidget<UTextBlock>();
	UHorizontalBoxSlot* CaptionSlot = Row->AddChildToHorizontalBox(CaptionWidget);
	CaptionSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	CaptionSlot->SetVerticalAlignment(VAlign_Center);
	NameInput = WidgetTree->ConstructWidget<UEditableTextBox>();
	Row->AddChildToHorizontalBox(NameInput)->SetSize(FSlateChildSize(ESlateSizeRule::Fill));

	SetLineHeight(Setting.PrimaryData.LineHeight);
	SetCaptionText(Setting.PrimaryData.Caption);
	SetPadding(Setting.PrimaryData.Padding);
	NameInput->TextDelegate.BindDynamic(this, &ThisClass::GetPlayerNameText);
	NameInput->OnTextChanged.AddDynamic(this, &ThisClass::OnPlayerNameEdited);
	Super::OnAddSetting(Setting);
}

void UBmrPlayerNameSetting::ApplyTheme_Implementation()
{
	Super::ApplyTheme_Implementation();

	const USettingsDataAsset& Settings = USettingsDataAsset::Get();
	const FMiscThemeData& Theme = Settings.GetMiscThemeData();
	const FSettingsThemeData& InputTheme = Settings.GetUserInputThemeData();
	CaptionWidget->SetFont(Theme.TextAndCaptionFont);
	CaptionWidget->SetColorAndOpacity(Theme.TextAndCaptionColor);

	FSlateBrush Background;
	Background.SetResourceObject(InputTheme.Texture);
	Background.ImageSize = InputTheme.Size;
	Background.DrawAs = InputTheme.DrawAs;
	Background.Margin = InputTheme.Margin;
	Background.TintColor = Theme.ThemeColorNormal;
	FEditableTextBoxStyle Style = NameInput->GetWidgetStyle();
	Style.BackgroundImageNormal = Background;
	Background.TintColor = Theme.ThemeColorHover;
	Style.BackgroundImageHovered = Background;
	Background.TintColor = Theme.ThemeColorExtra;
	Style.BackgroundImageFocused = Background;
	Style.BackgroundImageReadOnly = Background;
	Style.Padding = InputTheme.Padding;
	Style.TextStyle.SetFont(Theme.TextAndCaptionFont);
	Style.TextStyle.SetColorAndOpacity(Theme.TextAndCaptionColor);
	Style.ForegroundColor = Theme.TextAndCaptionColor;
	Style.ReadOnlyForegroundColor = Theme.ThemeColorExtra;
	NameInput->SetWidgetStyle(Style);
}

FText UBmrPlayerNameSetting::GetPlayerNameText()
{
	const ABmrPlayerState* PlayerState = Cast<ABmrPlayerState>(PrimaryDataInternal.GetSettingOwner(this));
	FString NewName = PlayerState ? PlayerState->GetPendingPlayerName() : FString();
	if (!NewName.Equals(CachedPlayerNameText.ToString(), ESearchCase::CaseSensitive))
	{
		CachedPlayerNameText = FText::AsCultureInvariant(MoveTemp(NewName));
	}
	return CachedPlayerNameText;
}

void UBmrPlayerNameSetting::OnPlayerNameEdited(const FText& Text)
{
	ABmrPlayerState* PlayerState = Cast<ABmrPlayerState>(PrimaryDataInternal.GetSettingOwner(this));
	if (!PlayerState)
	{
		return;
	}

	FString NewName = Text.ToString();
	const bool bTruncated = MaxCharactersNumber > 0 && NewName.Len() > MaxCharactersNumber;
	if (bTruncated)
	{
		NewName.LeftInline(MaxCharactersNumber);
	}
	if (!PlayerState->GetPendingPlayerName().Equals(NewName, ESearchCase::CaseSensitive))
	{
		PlayerState->SetPendingPlayerName(NewName);
		GetSettingsWidgetChecked().OnAnySettingSet(PrimaryDataInternal);
		GetSettingsWidgetChecked().PlayUIClickSFX();
	}
	if (bTruncated)
	{
		// Reapply the text binding after trimming a pasted nickname.
		NameInput->SetText(FText::AsCultureInvariant(NewName));
		NameInput->SynchronizeProperties();
	}
}
