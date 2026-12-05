// SPDX-License-Identifier: Apache-2.0
#include "nana/nana.h"
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
int main(int argc,char**argv){if(argc!=2){std::cerr<<"usage: nana-inspect MODEL.nqnx\n";return 2;}std::ifstream in(argv[1],std::ios::binary);std::vector<char>b((std::istreambuf_iterator<char>(in)),{});nana_format_info i{};auto s=nana_inspect_nqnx(b.data(),b.size(),&i);if(s!=NANA_OK){std::cerr<<"NQNX: "<<nana_status_message(s)<<'\n';return 1;}std::cout<<"NQNX v1 sections="<<i.sections<<" payload_bytes="<<i.payload_bytes<<'\n';}
