#include <libc/core.h>
#include <Am/Git/ConsoleKind.h>
#include <libc/Am/Git/ConsoleKind.h>
#include <libc/core_inline_functions.h>

// Linux, macOS and MorphOS terminals take UTF-8, so nothing is converted.
// See ConsoleKind.aml.

/* Class lifecycle natives: ConsoleKind has no fields or native state. */
function_result Am_Git_ConsoleKind__native_init_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	return __result;
}

function_result Am_Git_ConsoleKind__native_mark_children_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	return __result;
}

function_result Am_Git_ConsoleKind__native_release_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	return __result;
}

function_result Am_Git_ConsoleKind_isAmigaConsole_0()
{
	function_result __result = { .has_return_value = true };
	__result.return_value.value.bool_value = false;
	return __result;
}
