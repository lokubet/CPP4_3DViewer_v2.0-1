#ifndef TESTS_H
#define TESTS_H

#define _TESTS_FOR_PROJECT_ 1

#ifndef __has_feature
// GCC have not __has_feature
// This define allows to suppress address san warning
#define __has_feature(feature) 0
#endif

#if __has_feature(address_sanitizer) || defined(__SANITIZE_ADDRESS__)
#ifdef __cplusplus
extern "C"
#endif

    const char*
    __asan_default_options() {
  return "new_delete_type_mismatch=0";
}
#endif

#include <algorithm>

#include "../classes/controller.h"
#include "gtest/gtest.h"
#include "tests.h"
#include "tests.hpp"

#endif