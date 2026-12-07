#include <libc/core.h>
#include <Am/Git/FileStat.h>
#include <libc/Am/Git/FileStat.h>
#include <Am/Lang/String.h>
#include <Am/Lang/Object.h>
#include <libc/core_inline_functions.h>

#include <sys/stat.h>

// lstat() of one path, reported as the git index's stat-cache fields.
// Real git compares ALL of these against the index entry, so a partial
// stat (mtime seconds only, everything else zero) makes the first
// `git status` after an am-git clone re-hash every file and rewrite
// .git/index. See FileStat.aml for the AmLang side.
//
// The index fields are 32-bit, so every value is truncated to 32 bits
// exactly like git does (plain cast to uint32 in cache-tree/stat code).

static unsigned int am_git_trunc32(long long v)
{
	return (unsigned int) v;
}

/* Class lifecycle natives: FileStat has no AmLang fields, so there is
 * no per-instance native state to manage (same shape as CommandChannel). */
function_result Am_Git_FileStat__native_init_0(aobject * const this)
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

function_result Am_Git_FileStat__native_release_0(aobject * const this)
{
	function_result __result = { .has_return_value = false };
	bool __returning = false;
__exit: ;
	return __result;
}

function_result Am_Git_FileStat_lstat_0(aobject * path, aobject * out)
{
	function_result __result = { .has_return_value = true };
	__result.return_value.value.bool_value = false;

	string_holder *path_holder = (string_holder *) ((char *) path + sizeof(aobject));
	array_holder *oah = (array_holder *) ((char *) out + sizeof(aobject));
	if (oah->size < 9 || oah->item_size != sizeof(long long)) {
		return __result;
	}

	struct stat s;
	if (lstat(path_holder->string_value, &s) != 0) {
		return __result;
	}

	long long *o = (long long *) oah->array_data;
#if defined(__APPLE__)
	/* macOS names the nanosecond fields st_ctimespec / st_mtimespec. */
	o[0] = (long long) am_git_trunc32((long long) s.st_ctimespec.tv_sec);
	o[1] = (long long) am_git_trunc32((long long) s.st_ctimespec.tv_nsec);
	o[2] = (long long) am_git_trunc32((long long) s.st_mtimespec.tv_sec);
	o[3] = (long long) am_git_trunc32((long long) s.st_mtimespec.tv_nsec);
#elif defined(__MORPHOS__)
	/* MorphOS' SDK may not provide st_ctim/st_mtim — fall back to
	 * whole seconds and 0 nanoseconds so it still compiles. */
	o[0] = (long long) am_git_trunc32((long long) s.st_ctime);
	o[1] = 0;
	o[2] = (long long) am_git_trunc32((long long) s.st_mtime);
	o[3] = 0;
#else
	/* Linux: st_ctim / st_mtim. */
	o[0] = (long long) am_git_trunc32((long long) s.st_ctim.tv_sec);
	o[1] = (long long) am_git_trunc32((long long) s.st_ctim.tv_nsec);
	o[2] = (long long) am_git_trunc32((long long) s.st_mtim.tv_sec);
	o[3] = (long long) am_git_trunc32((long long) s.st_mtim.tv_nsec);
#endif
	o[4] = (long long) am_git_trunc32((long long) s.st_dev);
	o[5] = (long long) am_git_trunc32((long long) s.st_ino);
	o[6] = (long long) am_git_trunc32((long long) s.st_uid);
	o[7] = (long long) am_git_trunc32((long long) s.st_gid);
	o[8] = (long long) am_git_trunc32((long long) s.st_size);

	__result.return_value.value.bool_value = true;
	return __result;
}
