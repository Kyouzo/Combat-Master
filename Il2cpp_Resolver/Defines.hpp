#pragma once
#include <assert.h>
// Disable Asserts
// #define IL2CPP_ASSERT(x) assert(0)
#ifndef IL2CPP_ASSERT
#define IL2CPP_ASSERT(x) assert(x)
#endif

#ifndef IL2CPP_MAIN_MODULE
#define IL2CPP_MAIN_MODULE "Project.dll"
#endif

#define IL2CPP_INIT_EXPORT "emXPmLUuoPR"

#define IL2CPP_CLASS_FROM_NAME_EXPORT "etIgYqMGBTj"
#define IL2CPP_CLASS_GET_TYPE_EXPORT "rBBtHuCQjPL"

#define IL2CPP_CLASS_GET_FIELDS "dvnHzpFiKhe"
#define IL2CPP_CLASS_GET_FIELD_FROM_NAME_EXPORT "bljLN_VuatI"

#define IL2CPP_CLASS_GET_METHODS "wwlPDayBOUV"
#define IL2CPP_CLASS_GET_METHOD_FROM_NAME_EXPORT "BfmNBPOFdWH"

#define IL2CPP_CLASS_GET_PROPERTY_FROM_NAME_EXPORT "YCfHljSKetv"

#define IL2CPP_DOMAIN_GET_EXPORT "ApzldXylDWR"
#define IL2CPP_DOMAIN_GET_ASSEMBLIES_EXPORT "gobBtMyApTj"

#define IL2CPP_FREE_EXPORT "pWXIggAgkKK"

#define IL2CPP_IMAGE_GET_CLASS_EXPORT "sEfnFqjmWJN"
#define IL2CPP_IMAGE_GET_CLASS_COUNT_EXPORT "eTLADjuMyXv"

#define IL2CPP_RESOLVE_FUNC_EXPORT "BvOkqJhjjkb"

#define IL2CPP_STRING_NEW_EXPORT "HVsgcDrnuqH"

#define IL2CPP_THREAD_ATTACH_EXPORT "ZxbKYsbhTwf"
#define IL2CPP_THREAD_DETACH_EXPORT "OoiRpAhKmoS"

#define IL2CPP_TYPE_GET_OBJECT_EXPORT "OGdxlYqyamx"

#define IL2CPP_CLASS_FROM_TYPE_EXPORT "nAwDcisvKeb"
#define IL2CPP_TYPE_GET_NAME_EXPORT "ySfCbKcrsLP"

#define IL2CPP_METHOD_GET_PARAM_NAME_EXPORT "PfpABMJMPMv"

#define IL2CPP_CALLING_CONVENTION __fastcall *

/* 
sub_471890 → il2cpp_init 48 89 5C 24 ? 48 89 74 24 ? 55 57 41 54 41 56 41 57 48 8B EC 48 81 EC ? ? ? ? 4C 8B F9 4C 8D 25
sub_490850 → il2cpp_domain_get 48 83 EC ? 48 8B 05 ? ? ? ? 48 85 C0 75 ? 33 D2
sub_48F1B0 → il2cpp_thread_attach 40 53 48 83 EC ? 48 8B D9 4C 8D 05 ? ? ? ? 48 8B 0D
sub_4B2E10 → il2cpp_domain_assembly_open 48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 C7 C6
sub_025B80 → il2cpp_assembly_get_image 48 8B 01 C3 CC CC CC CC CC CC CC CC CC CC CC CC 48 83 79
sub_4C11E0 → il2cpp_class_from_name E9 ? ? ? ? CC CC CC CC CC CC CC CC CC CC CC 40 53 48 83 EC ? 48 8B 49
sub_4C2630 → il2cpp_class_get_method_from_name 48 83 EC ? 45 33 C9 48 C7 44 24 ? ? ? ? ? E8 ? ? ? ? 48 83 C4 ? C3 CC CC CC CC CC CC 48 83 EC ? 48 C7 44 24
sub_4B3EA0 → il2cpp_object_new 48 89 5C 24 ? 57 48 83 EC ? 48 8B D9 E8 ? ? ? ? 48 83 7B
sub_4BA8B0 → gc write barrier 48 89 11 E9 ? ? ? ? CC CC CC CC CC CC CC CC E9
sub_46D820 → il2cpp_string_new_len 8B 51 ? 48 8B 09 E9 ? ? ? ? CC
*/