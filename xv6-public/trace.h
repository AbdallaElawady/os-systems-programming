#include "types.h"

#define PATH_LENGTH 256

struct opentracer
{
  uint count;
  char path[PATH_LENGTH];
  uint istraced;
};

struct readcount
{
  uint count;
};