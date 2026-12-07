#include <libc/core.h>
#include <Am/Git/ConsoleKind.h>
#include <amigaos/Am/Git/ConsoleKind.h>
#include <libc/core_inline_functions.h>

#include <amigaos/amiga.h>
#include <exec/types.h>
#include <dos/dos.h>
#include <proto/exec.h>
#include <proto/dos.h>

/* True when standard output is a console window (IsInteractive), the
 * only case where am-git converts its UTF-8 output to ISO-8859-1 for
 * display. Redirected output (a file, PIPE:) keeps the raw bytes.
 * See ConsoleKind.aml and ConsoleText.aml. */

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
	BPTR out = Output();
	__result.return_value.value.bool_value = (out != 0 && IsInteractive(out)) ? true : false;
	return __result;
}
