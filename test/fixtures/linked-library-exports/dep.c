#include "fixture.h"

VISIBLE int
dep(void) {
  return 3;
}

VISIBLE int
dep_shared(void) {
  return 4;
}

VISIBLE int
dep_unlisted(void) {
  return 5;
}
