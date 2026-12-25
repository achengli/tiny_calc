#ifndef TINY_H
#define TINY_H

#if defined(__has_include)
#  if __has_include("tiny_calc_opts.h")
#    include "tiny_calc_opts.h"
#  else
#    include "tiny_calc_opts_template.h"
#  endif
#else
#  include "tiny_calc_opts_template.h"
#endif

#define oK 0
#define fucK -1

#endif
