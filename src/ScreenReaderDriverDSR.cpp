/**
 *  Product:        Tolk
 *  File:           ScreenReaderDriverDSR.cpp
 *  Description:    Driver for the DSR (Demirolcen Screen Reader) screen reader.
 *  Copyright:      (c) 2026, Demirolcen
 *  License:        LGPLv3
 */
// The DSR SDK provides a header and import libraries,
// but we don't use these in order to support running even if the DLL is missing.
// The 32-bit and 64-bit client modules have the same name (libs/x86 and libs/x64).
// There is no ARM64 module: ARM64EC loads the x64 module in-process and ARM64
// drives it through the embedded 64-bit helper (see src/Tolk.cpp).
#include "ScreenReaderDriverDSR.h"
#include "TolkDebug.h"
#include "TolkLibrary.h"
ScreenReaderDriverDSR::ScreenReaderDriverDSR() :
  ScreenReaderDriver(L"DSR", true, true),
  controller(nullptr),
  dsrController_testIfRunning(nullptr),
  dsrController_speakText(nullptr),
  dsrController_cancelSpeech(nullptr),
  dsrController_brailleMessage(nullptr)
{
  TOLK_LOG_INFO("DSR: Loading dsrControllerClient.dll");
  controller = TolkLoadLibrary(L"dsrControllerClient.dll");
  if (!controller) {
    TOLK_LOG_WARN("DSR: DLL not found, driver disabled");
    return;
  }
  TOLK_LOG_INFO("DSR: DLL loaded successfully");
  dsrController_testIfRunning = (DSRController_testIfRunning)GetProcAddress(controller, "dsrController_testIfRunning");
  dsrController_speakText = (DSRController_speakText)GetProcAddress(controller, "dsrController_speakText");
  dsrController_cancelSpeech = (DSRController_cancelSpeech)GetProcAddress(controller, "dsrController_cancelSpeech");
  dsrController_brailleMessage = (DSRController_brailleMessage)GetProcAddress(controller, "dsrController_brailleMessage");
  int loadedCount = (dsrController_testIfRunning?1:0) + (dsrController_speakText?1:0) +
                    (dsrController_cancelSpeech?1:0) + (dsrController_brailleMessage?1:0);
  TOLK_LOG_INFO("DSR: Loaded %d/4 API functions", loadedCount);
}
ScreenReaderDriverDSR::~ScreenReaderDriverDSR() {
  if (controller) {
    TOLK_LOG_INFO("DSR: Unloading DLL");
    FreeLibrary(controller);
  }
}
bool ScreenReaderDriverDSR::Speak(const wchar_t *str, bool interrupt) {
  // DSR interrupts by itself when asked to, no separate call to Silence() is needed.
  if (dsrController_speakText) return (dsrController_speakText(str, interrupt ? 1 : 0) == 0);
  return false;
}
bool ScreenReaderDriverDSR::Braille(const wchar_t *str) {
  if (dsrController_brailleMessage) return (dsrController_brailleMessage(str) == 0);
  return false;
}
bool ScreenReaderDriverDSR::Silence() {
  if (dsrController_cancelSpeech) return (dsrController_cancelSpeech() == 0);
  return false;
}
bool ScreenReaderDriverDSR::IsActive() {
  // Performance: Check cache first (CACHE_TIMEOUT_MS timeout)
  DWORD currentTime = GetTickCount();
  if ((currentTime - lastIsActiveTime) < CACHE_TIMEOUT_MS) {
    return cachedIsActive;
  }

  // Returns immediately if DSR is not running in this Windows session.
  if (dsrController_testIfRunning) {
    cachedIsActive = (dsrController_testIfRunning() == 0);
  } else {
    cachedIsActive = false;
  }
  lastIsActiveTime = currentTime;
  return cachedIsActive;
}
