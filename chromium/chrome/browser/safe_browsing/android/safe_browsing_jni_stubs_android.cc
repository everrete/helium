// Copyright 2026 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#include "chrome/browser/safe_browsing/android/password_protection/password_reuse_controller_android.h"
#include "chrome/browser/safe_browsing/android/suspicious_site_controller_android.h"

namespace safe_browsing {

void PasswordReuseControllerAndroid::ShowCheckPasswords() {}

void PasswordReuseControllerAndroid::IgnoreDialog() {}

void PasswordReuseControllerAndroid::CloseDialog() {}

void SuspiciousSiteControllerAndroid::CloseDialog(
    ui::ModalDialogWrapper::DismissalCause dismissal_cause) {}

void SuspiciousSiteControllerAndroid::HandleBackNavigation(
    UserInteraction interaction_type) {}

void SuspiciousSiteControllerAndroid::OnContinueButtonClicked() {}

void SuspiciousSiteControllerAndroid::OnHelpCenterLinkClicked() {}

}  // namespace safe_browsing
