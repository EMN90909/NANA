// SPDX-License-Identifier: Apache-2.0
#include <noqeri/leash_runtime.h>
extern "C" int nana_noqeri_arena_smoke(size_t bytes){nq_leash_arena*a=nq_leash_arena_create(bytes);if(!a)return 0;void*p=nq_leash_arena_alloc(a,64,64);nq_leash_arena_destroy(a);return p!=nullptr;}
