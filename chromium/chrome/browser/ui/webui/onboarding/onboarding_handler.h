// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_HANDLER_H_
#define CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_HANDLER_H_

#include <string>

#include "base/memory/raw_ptr.h"
#include "base/values.h"
#include "build/build_config.h"
#include "components/prefs/pref_change_registrar.h"
#include "content/public/browser/web_ui_message_handler.h"
#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "base/memory/weak_ptr.h"
#include "base/scoped_observation.h"
#include "extensions/browser/extension_registry_observer.h"
#include "extensions/browser/webstore_install_result.h"
#endif

class PrefService;
class Profile;

namespace content {
class BrowserContext;
}

#if !BUILDFLAG(ENABLE_EXTENSIONS)
class OnboardingMessageHandler : public content::WebUIMessageHandler {
#else
class OnboardingMessageHandler : public content::WebUIMessageHandler,
                                 public extensions::ExtensionRegistryObserver {
#endif
 public:
  explicit OnboardingMessageHandler(content::BrowserContext* browser_context);
  OnboardingMessageHandler(const OnboardingMessageHandler&) = delete;
  OnboardingMessageHandler& operator=(const OnboardingMessageHandler&) = delete;
  ~OnboardingMessageHandler() override;

  void RegisterMessages() override;

 private:
  base::DictValue GetPreferencesDict();
  void HandleGetPreferences(const base::ListValue& args);
  void HandleAcceptSchema(const base::ListValue& args);
  void HandleSetPreference(const base::ListValue& args);
  void OnPreferencesChanged();

#if !BUILDFLAG(IS_ANDROID)
  void HandleGetProfileName(const base::ListValue& args);
  void HandleSetProfileName(const base::ListValue& args);
#endif

#if BUILDFLAG(IS_MAC)
  void HandleOpenFilesAndFoldersSettings(const base::ListValue& args);
#endif

#if BUILDFLAG(ENABLE_EXTENSIONS)
  void HandleGetExtensions(const base::ListValue& args);
  void HandleInstallExtension(const base::ListValue& args);

  void DoInstallExtension(const std::string& callback_id,
                          const std::string& extension_id);
  void DoEnableExtension(const std::string& callback_id,
                         const std::string& extension_id);
  void OnExtensionInstallFinished(std::string callback_id,
                                  bool success,
                                  const std::string& error,
                                  extensions::webstore_install::Result);

  // extensions::ExtensionRegistryObserver:
  void OnExtensionLoaded(content::BrowserContext*,
                         const extensions::Extension*) override;
  void OnExtensionUnloaded(content::BrowserContext*,
                           const extensions::Extension*,
                           extensions::UnloadedExtensionReason) override;
#endif

  raw_ptr<content::BrowserContext> browser_context_;
  raw_ptr<Profile> profile_;
  raw_ptr<PrefService> pref_service_;
  PrefChangeRegistrar pref_change_registrar_;

#if BUILDFLAG(ENABLE_EXTENSIONS)
  // extensions:ExtensionRegistryObserver:
  base::ScopedObservation<extensions::ExtensionRegistry,
                          extensions::ExtensionRegistryObserver>
      extension_registry_observation_{this};

  base::WeakPtrFactory<OnboardingMessageHandler> weak_ptr_factory_{this};
#endif
};

#endif  // CHROME_BROWSER_UI_WEBUI_ONBOARDING_ONBOARDING_HANDLER_H_
