#pragma once

#include "types.hpp"

typedef BOOL (*loom_test_function_t)();

struct loom_test_case_t
{
  UINT64 id;
  LPCCHAR name;
  loom_test_function_t function;
};

void InitTests();
UINT64 GetTestsCount();
loom_test_case_t* GetTests();