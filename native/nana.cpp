// SPDX-License-Identifier: Apache-2.0
#include "nana/nana.h"
#include <cctype>
#include <cstring>
#include <limits>
#include <string_view>
namespace {
constexpr size_t kMaxInput=64u*1024u*1024u;
uint32_t u32(const unsigned char*p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
uint64_t u64(const unsigned char*p){uint64_t v=0;for(unsigned i=0;i<8;i++)v|=uint64_t(p[i])<<(i*8);return v;}
bool bounded(size_t n,uint64_t o,uint64_t l){return o<=n&&l<=n-o;}
bool balanced(std::string_view s){int b=0,a=0;bool q=0,e=0,line=0,block=0;char prev=0;for(char c:s){if(line){if(c=='\n')line=0;continue;}if(block){if(prev=='*'&&c=='/')block=0;prev=c;continue;}if(q){if(e)e=0;else if(c=='\\')e=1;else if(c=='"')q=0;continue;}if(c=='"'){q=1;continue;}if(c=='/'&&prev=='/')line=1;else if(c=='*'&&prev=='/')block=1;else if(c=='{')++b;else if(c=='}'&&--b<0)return 0;else if(c=='[')++a;else if(c==']'&&--a<0)return 0;prev=c;}return !q&&!e&&!block&&!b&&!a;}
template<class F> nana_status lines(const char*t,size_t n,F f,size_t*out){if(!t||n>kMaxInput)return NANA_INVALID_ARGUMENT;size_t count=0,start=0;while(start<n){size_t end=start;while(end<n&&t[end]!='\n')++end;size_t len=end-start;if(len&&t[start+len-1]=='\r')--len;if(len&&t[start]!='#'){if(!f(std::string_view(t+start,len)))return NANA_FORMAT_ERROR;++count;}start=end+1;}if(out)*out=count;return NANA_OK;}
}
extern "C" nana_status nana_validate_nqon(const char*t,size_t n){return t&&n<=kMaxInput&&balanced({t,n})?NANA_OK:NANA_FORMAT_ERROR;}
extern "C" nana_status nana_validate_nqonl(const char*t,size_t n,size_t*out){return lines(t,n,[](std::string_view s){return balanced(s);},out);}
extern "C" nana_status nana_validate_nqsv(const char*t,size_t n,size_t*out){bool header=0;size_t width=0,physical=0;auto s=lines(t,n,[&](std::string_view s){if(!header){header=1;if(s.empty())return false;width=1;for(char c:s)if(c==' '||c=='\t')++width;return true;}size_t fields=s.empty()?0:1;bool q=0;for(char c:s){if(c=='"')q=!q;if(!q&&(c==' '||c=='\t'))++fields;}return !q&&fields==width;},&physical);if(out)*out=physical?physical-1:0;return s;}
extern "C" nana_status nana_inspect_nqnx(const void*d,size_t n,nana_format_info*out){if(!d||!out||n<64||n>kMaxInput)return NANA_INVALID_ARGUMENT;const auto*p=(const unsigned char*)d;if(std::memcmp(p,"NQNX",4)||p[4]!=1||p[6]!=64)return NANA_FORMAT_ERROR;uint64_t dir=u64(p+24),db=u64(p+32),payload=u64(p+40),pb=u64(p+48),sections=u32(p+20);if(sections>std::numeric_limits<uint64_t>::max()/32||db!=sections*32||!bounded(n,dir,db)||!bounded(n,payload,pb))return NANA_FORMAT_ERROR;uint64_t previous=0;for(uint64_t i=0;i<sections;i++){const auto*e=p+dir+i*32;uint32_t al=u32(e+4);uint64_t off=u64(e+8),len=u64(e+16);if(!al||(al&(al-1))||off%al||!bounded(n,off,len)||(i&&off<previous))return NANA_FORMAT_ERROR;previous=off+len;}out->abi=NANA_ABI_VERSION;out->size=sizeof(*out);out->sections=sections;out->payload_bytes=pb;return NANA_OK;}
extern "C" const char*nana_status_message(nana_status s){switch(s){case NANA_OK:return"ok";case NANA_INVALID_ARGUMENT:return"invalid argument";case NANA_IO_ERROR:return"I/O error";case NANA_FORMAT_ERROR:return"format error";case NANA_UNSUPPORTED:return"unsupported";case NANA_OUT_OF_MEMORY:return"out of memory";}return"unknown status";}
