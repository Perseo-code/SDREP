#include "types.h"
#include <stdlib.h>
SDREPDictionary sdrep_dict_init() {
    SDREPDictionary dict;
    dict.count = 0;
    dict.entries = malloc(sizeof(SDREPDictEntry));
    dict.entries->key = NULL;
    dict.entries->key_length = 0;
    dict.entries->next = NULL;
    return dict;
}

void sdrep_dict_insert(SDREPDictionary* dict, SDREPValue val) {
    SDREPDictEntry* last = dict->entries->next;
    while (last) {
        
    }
}