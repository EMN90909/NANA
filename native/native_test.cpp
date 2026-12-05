// SPDX-License-Identifier: Apache-2.0
#include "nana/nana.h"
#include <cassert>
#include <cstring>
int main(){const char*a="model = { name=\"demo\" layers=2 }";assert(nana_validate_nqon(a,strlen(a))==NANA_OK);const char*b="id=1 text=\"hello\"\nid=2 text=\"world\"\n";size_t n=0;assert(nana_validate_nqonl(b,strlen(b),&n)==NANA_OK&&n==2);const char*c="id name\n1 James\n2 Jane\n";assert(nana_validate_nqsv(c,strlen(c),&n)==NANA_OK&&n==2);unsigned char x[64]{};memcpy(x,"NQNX",4);x[4]=1;x[6]=64;nana_format_info i{};assert(nana_inspect_nqnx(x,sizeof(x),&i)==NANA_OK);}
