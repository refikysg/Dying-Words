#pragma once

// Compatibility shims for sdk/natives.h.
//
// sdk/natives.h is regenerated from the community native database and uses the
// modern RDR3 type names (AnimScene, PersChar, Volume, ...). Alexander Blade's
// SDK types.h predates them and does not define them. This header supplies only
// the missing aliases, so the regenerated header compiles against the stock SDK
// without touching - or redistributing - any SDK file.
//
// Typedefs are written as plain aliases (NOT as `typedef DWORD X;` where the SDK
// already has one) to avoid redefinition errors on MSVC.
//
// Included by script.h BEFORE natives.h.

#include <cstdint>

// Integral handle/value types missing from the 2019 SDK types.h.
typedef int AnimScene;
typedef int PersChar;
typedef int PopZone;
typedef int Prompt;
typedef int PropSet;
typedef int Volume;
typedef int ItemSet;

// The SDK does not define these two names; natives.h only uses them as return
// types in a handful of wrappers.
#ifndef __RDR3_COMPAT_UINT_NAMED
#define __RDR3_COMPAT_UINT_NAMED
#endif
