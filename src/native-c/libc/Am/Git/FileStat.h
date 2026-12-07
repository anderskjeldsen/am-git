#pragma once
#include <libc/core.h>
#include <Am/Git/FileStat.h>
#include <Am/Lang/Object.h>

// No per-instance native state: FileStat is a static-only native class,
// so this header only needs to exist for the include pattern shared with
// the other native classes (the function prototypes come from the
// amlc-generated <Am/Git/FileStat.h>).
