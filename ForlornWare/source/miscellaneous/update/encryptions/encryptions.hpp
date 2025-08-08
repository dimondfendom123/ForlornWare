#pragma once
#include "encryptionhelper.hpp"

#define PROTO_MEMBER1_ENC vmvalue0
#define PROTO_MEMBER2_ENC vmvalue1
#define PROTO_DEBUGISN_ENC vmvalue2
#define PROTO_TYPEINFO_ENC vmvalue3
#define PROTO_DEBUGNAME_ENC vmvalue4

#define LSTATE_STACKSIZE_ENC vmvalue2
#define LSTATE_GLOBAL_ENC vmvalue0

#define CLOSURE_FUNC_ENC vmvalue0
#define CLOSURE_CONT_ENC vmvalue2
#define CLOSURE_DEBUGNAME_ENC vmvalue1

#define TABLE_MEMBER_ENC vmvalue0
#define TABLE_META_ENC vmvalue0

#define UDATA_META_ENC vmvalue3

#define TSTRING_HASH_ENC vmvalue1
#define TSTRING_LEN_ENC vmvalue0

#define GSTATE_TTNAME_ENC vmvalue0
#define GSTATE_TMNAME_ENC vmvalue0