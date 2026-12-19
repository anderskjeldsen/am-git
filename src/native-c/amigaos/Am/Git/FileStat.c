#include <libc/core.h>
#include <Am/Git/FileStat.h>
#include <amigaos/Am/Git/FileStat.h>
#include <Am/Lang/ClassRef.h>
#include <Am/Lang/Object.h>
#include <Am/Lang/String.h>
#include <Am/Lang/ULong.h>
#include <Am/Lang/Array.h>
#include <Am/Lang/Bool.h>
#include <libc/core_inline_functions.h>

/* AmigaOS stub: AmigaDOS has no POSIX lstat, so report "not available".
 * The AmLang caller (FileStat.refreshEntry) sees false and keeps the
 * old File-based partial stat (mtime seconds, ctime mirrored, the rest
 * zeroed) exactly as before. Deliberately C89-ish: no POSIX headers. */

function_result Am_Git_FileStat__native_init_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	bool __returning = false;
	__increase_reference_count(this);
__exit: ;
	__decrease_reference_count(this);
	return __result;
}

function_result Am_Git_FileStat__native_release_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	bool __returning = false;
__exit: ;
	return __result;
}

function_result Am_Git_FileStat__native_mark_children_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	bool __returning = false;
__exit: ;
	return __result;
}

function_result Am_Git_FileStat_lstat_0(aobject * path, aobject * out)
{
	function_result __result = { .has_return_value = true };
	bool __returning = false;
	__increase_reference_count(path);
	__increase_reference_count(out);
	__result.return_value.value.bool_value = false;
__exit: ;
	__decrease_reference_count(path);
	__decrease_reference_count(out);
	return __result;
}
