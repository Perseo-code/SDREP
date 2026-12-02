#pragma once
#include <stdint.h>
#include <stdbool.h>
typedef enum SDREPValueType : uint8_t {
    SDREP_TYPE_NULL,
    SDREP_TYPE_BOOL,
    SDREP_TYPE_INT32,
    SDREP_TYPE_INT64,
    SDREP_TYPE_FLOAT,
    SDREP_TYPE_DOUBLE,
    SDREP_TYPE_STRING,
    SDREP_TYPE_BINARY,
    SDREP_TYPE_ARRAY,
    SDREP_TYPE_DICTIONARY
} SDREPValueType;

typedef struct SDREPValue {
    SDREPValueType type;

    union {
        bool boolean;
        int32_t int32;
        int64_t int64;
        float float32;
        double float64;

        struct {
            uint32_t length;
            char* data;
        } string;

        struct {
            uint32_t length;
            uint8_t* data;
        } binary;

        struct {
            uint32_t count;
            struct SDREPValue* values;
        } array;

        struct {
            uint32_t count;
            struct SDREPDictEntry* entries;
        } dictionary;
    } value;
} SDREPValue;

typedef struct SDREPDictEntry {
    uint16_t key_length;
    char* key;
    SDREPValue value;
    struct SDREPDictEntry* next;
} SDREPDictEntry;

typedef struct SDREPDictionary {
    uint32_t count;
    SDREPDictEntry* entries;
} SDREPDictionary;

/*
Dictionaries

sdrep_dict_init() — Initialize a dictionary.

sdrep_dict_set() — Insert or update an entry.

sdrep_dict_get() — Retrieve an entry.

sdrep_dict_remove() — Remove an entry.

sdrep_dict_free() — Free allocated memory.

sdrep_dict_serialize() — Convert it into binary data.

sdrep_dict_deserialize() — Reconstruct it from binary data.
*/

SDREPDictionary sdrep_dict_init();
void sdrep_dict_insert(SDREPDictionary*, SDREPValue);
SDREPValue sdrep_dict_get(SDREPDictionary*, const char*);
void sdrep_dict_remove(SDREPDictionary*, const char*);
void sdrep_dict_free(SDREPDictionary*);
uint8_t* sdrep_dict_serialize(SDREPDictionary*);
SDREPDictionary sdrep_dict_deserialize(uint8_t*);