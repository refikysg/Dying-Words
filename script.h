#pragma once

// main.h / types.h / enums.h / nativeCaller.h come from YOUR ScriptHookRDR2
// SDK (the dev-c.com download), which the project puts on the include path
// ahead of sdk\ - so the sdk\ copies of Blade's headers are never read.
// natives.h is the regenerated nativedb header in sdk\; it is found there.
#include "main.h"
#include "types.h"
#include "enums.h"
#include "natives.h"

void ScriptMain();
