#include "pch.h"
#include "ProfilePage.h"
#if __has_include("ProfilePage.g.cpp")
#include "ProfilePage.g.cpp"
#endif
#include "App.h"
#include "ControlHelper.h"
#include "Profile.h"
#include "ShortcutControl.h"
#include "Logger.h"

using namespace ::Magpie;
using namespace winrt;
using namespace Windows::UI::Xaml::Controls::Primitives;
using namespace Windows::UI::Xaml::Input;

namespace winrt::Magpie::implementation {

void ProfilePage::OnNavigatedTo(Navigation::NavigationEventArgs const& args) {
	int profileIdx = args.Parameter().try_as<int>().value();
	::Magpie::Logger::Get().Info(fmt::format("[fork] ProfilePage::OnNavigatedTo {}", profileIdx));
	_viewModel = make_self<ProfileViewModel>(profileIdx);
	::Magpie::Logger::Get().Info("[fork] ProfilePage::OnNavigatedTo fin");
	::Magpie::Logger::Get().Flush();
}

void ProfilePage::ComboBox_DropDownOpened(IInspectable const& sender, IInspectable const&) {
	ControlHelper::ComboBox_DropDownOpened(sender);
}

// Fork: se marca en Loaded (desde sender) y no en OnNavigatedTo, donde el control aún no
// existía. IsReducedScale no está en el IDL: se llama a la implementación con get_self.
void ProfilePage::ReducedScaleShortcutControl_Loaded(IInspectable const& sender, RoutedEventArgs const&) {
	::Magpie::Logger::Get().Info("[fork] ReducedScaleShortcutControl_Loaded");
	::Magpie::Logger::Get().Flush();
	try {
		if (auto control = sender.try_as<winrt::Magpie::ShortcutControl>()) {
			get_self<ShortcutControl>(control)->IsReducedScale(true);
		}
	} catch (const hresult_error& e) {
		::Magpie::Logger::Get().ComError("[fork] ReducedScaleShortcutControl_Loaded", e.code());
	} catch (...) {
		::Magpie::Logger::Get().Error("[fork] ReducedScaleShortcutControl_Loaded: excepción desconocida");
	}
	::Magpie::Logger::Get().Info("[fork] ReducedScaleShortcutControl_Loaded fin");
	::Magpie::Logger::Get().Flush();
}

// Fork: el tamaño se rellena y se guarda desde código en lugar de con x:Bind
void ProfilePage::ReducedScaleComboBox_Loaded(IInspectable const& sender, RoutedEventArgs const&) {
	::Magpie::Logger::Get().Info("[fork] ReducedScaleComboBox_Loaded");
	::Magpie::Logger::Get().Flush();
	try {
		if (auto comboBox = sender.try_as<ComboBox>(); comboBox && _viewModel) {
			_isLoadingReducedScale = true;
			comboBox.SelectedIndex(_viewModel->ReducedScaleIndex());
			_isLoadingReducedScale = false;
		}
	} catch (const hresult_error& e) {
		_isLoadingReducedScale = false;
		::Magpie::Logger::Get().ComError("[fork] ReducedScaleComboBox_Loaded", e.code());
	} catch (...) {
		_isLoadingReducedScale = false;
		::Magpie::Logger::Get().Error("[fork] ReducedScaleComboBox_Loaded: excepción desconocida");
	}
	::Magpie::Logger::Get().Info("[fork] ReducedScaleComboBox_Loaded fin");
	::Magpie::Logger::Get().Flush();
}

void ProfilePage::ReducedScaleComboBox_SelectionChanged(IInspectable const& sender, SelectionChangedEventArgs const&) {
	if (_isLoadingReducedScale || !_viewModel) {
		return;
	}

	try {
		if (auto comboBox = sender.try_as<ComboBox>()) {
			const int idx = comboBox.SelectedIndex();
			if (idx >= 0) {
				_viewModel->ReducedScaleIndex(idx);
			}
		}
	} catch (const hresult_error& e) {
		::Magpie::Logger::Get().ComError("[fork] ReducedScaleComboBox_SelectionChanged", e.code());
	}
}

void ProfilePage::NumberBox_Loaded(IInspectable const& sender, RoutedEventArgs const&) {
	ControlHelper::NumberBox_Loaded(sender);
}

void ProfilePage::InitialWindowedScaleFactorComboBox_SelectionChanged(IInspectable const&, SelectionChangedEventArgs const&) {
	if ((InitialWindowedScaleFactor)_viewModel->InitialWindowedScaleFactor() == InitialWindowedScaleFactor::Custom) {
		InitialWindowedScaleFactorComboBox().MinWidth(0);
		CustomInitialWindowedScaleFactorNumberBox().Visibility(Visibility::Visible);
		CustomInitialWindowedScaleFactorLabel().Visibility(Visibility::Visible);
	} else {
		const double minWidth = App::Get().Resources()
			.Lookup(box_value(L"SettingsCardContentMinWidth"))
			.try_as<double>().value();
		InitialWindowedScaleFactorComboBox().MinWidth(minWidth);
		CustomInitialWindowedScaleFactorNumberBox().Visibility(Visibility::Collapsed);
		CustomInitialWindowedScaleFactorLabel().Visibility(Visibility::Collapsed);
	}
}

void ProfilePage::CursorScalingComboBox_SelectionChanged(IInspectable const&, SelectionChangedEventArgs const&) {
	if ((CursorScaling)_viewModel->CursorScaling() == CursorScaling::Custom) {
		CursorScalingComboBox().MinWidth(0);
		CustomCursorScaleFactorNumberBox().Visibility(Visibility::Visible);
		CustomCursorScaleFactorLabel().Visibility(Visibility::Visible);
	} else {
		const double minWidth = App::Get().Resources()
			.Lookup(box_value(L"SettingsCardContentMinWidth"))
			.try_as<double>().value();
		CursorScalingComboBox().MinWidth(minWidth);
		CustomCursorScaleFactorNumberBox().Visibility(Visibility::Collapsed);
		CustomCursorScaleFactorLabel().Visibility(Visibility::Collapsed);
	}
}

void ProfilePage::RenameMenuItem_Click(IInspectable const&, RoutedEventArgs const&) {
	RenameFlyout().ShowAt(MoreOptionsButton());
}

void ProfilePage::RenameFlyout_Opening(IInspectable const&, IInspectable const&) {
	TextBox tb = RenameTextBox();
	hstring name = _viewModel->Name();
	tb.Text(name);
	tb.SelectionStart(name.size());
}

void ProfilePage::RenameConfirmButton_Click(IInspectable const&, RoutedEventArgs const&) {
	RenameFlyout().Hide();
	_viewModel->Rename();
}

void ProfilePage::RenameTextBox_KeyDown(IInspectable const&, Input::KeyRoutedEventArgs const& args) {
	if (args.Key() == VirtualKey::Enter && _viewModel->IsRenameConfirmButtonEnabled()) {
		RenameConfirmButton_Click(nullptr, nullptr);
	}
}

void ProfilePage::ReorderMenuItem_Click(IInspectable const&, RoutedEventArgs const&) {
	ReorderFlyout().ShowAt(MoreOptionsButton());
}

void ProfilePage::DeleteMenuItem_Click(IInspectable const&, RoutedEventArgs const&) {
	DeleteFlyout().ShowAt(MoreOptionsButton());
}

void ProfilePage::DeleteButton_Click(IInspectable const&, RoutedEventArgs const&) {
	DeleteFlyout().Hide();
	_viewModel->Delete();
}

void ProfilePage::LaunchParametersTextBox_KeyDown(IInspectable const&, Input::KeyRoutedEventArgs const& args) {
	if (args.Key() == VirtualKey::Enter) {
		Focus(FocusState::Pointer);
	}
}

}
