#pragma once

// main.h / types.h / enums.h come from YOUR ScriptHookRDR2 SDK (the dev-c.com
// download). natives.h is the regenerated nativedb header in sdk\, which shadows
// the SDK's outdated one (it lacks the LAW:: bounty natives used by script.cpp).
// compat_types.h supplies the modern type names that natives.h needs but the
// 2019 SDK types.h does not define.
#include "main.h"
#include "types.h"
#include "enums.h"
#include "compat_types.h"
#include "natives.h"

void ScriptMain();