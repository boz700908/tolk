/**
 *  Product:        Tolk
 *  File:           ScreenReaderDriverDSR.h
 *  Description:    Driver for the DSR (Demirolcen Screen Reader) screen reader.
 *  Copyright:      (c) 2026, Demirolcen
 *  License:        LGPLv3
 */

#ifndef _SCREEN_READER_DRIVER_DSR_H_
#define _SCREEN_READER_DRIVER_DSR_H_

#include <windows.h>
#include "ScreenReaderDriver.h"

class ScreenReaderDriverDSR : public ScreenReaderDriver {
public:
  ScreenReaderDriverDSR();
  ~ScreenReaderDriverDSR();

public:
  bool Speak(const wchar_t *str, bool interrupt) override;
  bool Braille(const wchar_t *str) override;
  bool IsSpeaking() override { return false; }
  bool Silence() override;
  bool IsActive() override;

private:
  // All functions return a Windows error code, 0 means success.
  typedef unsigned long (__stdcall *DSRController_testIfRunning)();
  typedef unsigned long (__stdcall *DSRController_speakText)(const wchar_t *, int);
  typedef unsigned long (__stdcall *DSRController_cancelSpeech)();
  typedef unsigned long (__stdcall *DSRController_brailleMessage)(const wchar_t *);

private:
  HINSTANCE controller;
  DSRController_testIfRunning dsrController_testIfRunning;
  DSRController_speakText dsrController_speakText;
  DSRController_cancelSpeech dsrController_cancelSpeech;
  DSRController_brailleMessage dsrController_brailleMessage;
};

#endif // _SCREEN_READER_DRIVER_DSR_H_
