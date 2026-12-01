#include "stack.h"

// TODO: define definition in header file

wrongs stackPush(stacks_t* stk, stackElem_t elem) {
    ASSERT_OK(stk);
    wrongs wrong = ALL_OK;
    if (stk->size + 1 >= stk->capacity)
        wrong = stackExpansion(stk);

    if (wrong == ALL_OK) {
        stk->size++;
        stk->info[stk->size - 1] = elem;
    }
    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return wrong;
}   

wrongs stackExpansion(stacks_t* stk) {
    ASSERT_OK(stk);
    stackElem_t* temp = (stackElem_t*)realloc(stk->data, (stk->capacity * 2 + 2) * sizeof(stackElem_t));
    if (temp == NULL)
        return UNDER_FLOW;

    stk->capacity = stk->capacity * 2;
    stk->data = temp;
    stk->info = stk->data + 1;
    stk->info[stk->capacity] = canary2;

    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return stackFillPoizon(stk, stk->size, stk->capacity);
}



void stackDecrease(stacks_t* stk) {
    ASSERT_OK(stk);
    stackElem_t* temp = (stackElem_t*)realloc(stk->data, (stk->capacity / 2 + 2) * sizeof(stackElem_t));
    if (temp == NULL)
        return ;

    stk->capacity = stk->capacity / 2;
    stk->data = temp;
    stk->info = stk->data + 1;
    stk->info[stk->capacity] = canary2;

    stackUpdateHash(stk);
    ASSERT_OK(stk);
}


bool is_poizon(stackElem_t elem) {
    if ((isnan(elem) && isnan(POIZON)) || (!isnan(POIZON) && elem == POIZON))
        return true;
    return false;
}

// FIXME: return error code, write popped value via ptr
stackElem_t stackPop(stacks_t* stk) {
    ASSERT_OK(stk);
    if (stk->size <= 0)
        return POIZON;

    stackElem_t elem_pops = stk->info[--stk->size];
    stk->info[stk->size] = POIZON;

    stackUpdateHash(stk);
    if (stk->size > 0 && stk->capacity > stk->size * 3)
        stackDecrease(stk);


    ASSERT_OK(stk);
    return elem_pops;
}

wrongs stackDestruct(stacks_t* stk) {
    if (stk->data != NULL) {
        for (int i = 0; i < stk->capacity + 2; i++) {
            stk->data[i] = POIZON;
        }
        free(stk->data);
    }

    stk->info = NULL;
    stk->data = NULL;
    stk->capacity = -1;
    stk->size = -1;
    stk->hash_data = 0;
    stk->hash_struct = 0;

    return ALL_OK;
}

wrongs stackFillPoizon(stacks_t* stk, int start_fill, int end_fill) {
    ASSERT_OK(stk);
    if (end_fill > stk->capacity)
        return OVER_FLOW;
    for (int i = 0; i < end_fill; i++) {
        if (i < start_fill && is_poizon(stk->info[i]))
            return POIZON_BEFORE_END;

        else if (i >= start_fill)
            stk->info[i] = POIZON;
    }
    stackUpdateHash(stk);
    ASSERT_OK(stk);
    return ALL_OK;
}

wrongs stackInit(stacks_t* stk, int capacity
                 ON_DBG(, const char* filename, const char* var_name, int line)) {
    #ifdef STACK_DEBUG
    stk->file = filename;
    stk->name = var_name;
    stk->line = line;
    
    FILE* file = fopen(FILE_TXT, "w");
    fprintf(file, "Starting logs...\n");
    fclose(file);

    #endif

    if (capacity == 0)
        capacity = 1;
    if (capacity < 0 || stk == NULL)
        return WRONG_TYPE;

    stk->data = (stackElem_t*)malloc((capacity + 2) * sizeof(stackElem_t));
    if (stk->data == NULL) return OVER_FLOW;

    stk->data[0] = canary1;
    stk->data[capacity + 1] = canary2;
    stk->canary_stk1 = canary3;
    stk->canary_stk2 = canary4;
    stk->info = stk->data + 1;
    stk->capacity = capacity;
    stk->size = 0;

    stackUpdateHash(stk);
    stackFillPoizon(stk, 0, capacity);
    ASSERT_OK (stk);
    return ALL_OK;
}

void printfWrongs(enum wrongs wrong, stacks_t* stk, FILE* file) {
    const char* wrong_name;
    switch (wrong) {
        case ALL_OK:            wrong_name = "false alarm"; break;
        case OVER_FLOW:         wrong_name = "OVER_FLOW"; break;
        case UNDER_FLOW:        wrong_name = "UNDER_FLOW"; break;
        case POIZON_BEFORE_END: wrong_name = "break element is data"; break;
        case STACK_NULL:        wrong_name = "pointer is null"; break;
        case DATA_NULL:         wrong_name = "data is null"; break;
        case USE_AFTER_FREE:    wrong_name = "wrong usage after free"; break;
        case WRONG_TYPE:        wrong_name = "wrong type in program"; break;
        case DEAD_CANARY:       wrong_name = "canary was dead"; break;
        case DEAD_HASH:         wrong_name = "hash was wrong calculated"; break;
				// TODO: default: break;
    }
    fprintf(file, "stacks_t \"%s\" [%p] created by %s at %d with WRONG [%s]\n", stk->name,
                                                                                (void*)stk,
                                                                                stk->file,
                                                                                stk->line,
                                                                                wrong_name);

}

void stackDump(stacks_t* stk) {
    ASSERT_OK(stk);
    printf("stacks_t \"%s\" [%p] created by %s at %d {\n", stk->name,
                                                          (void*)stk,
                                                          stk->file,
                                                          stk->line);
    printf("\tcapacity = %d\n", stk->capacity);
    printf("\tsize = %d\n", stk->size);
    printf("data [%p] {\n", (void*)stk->data);
    printf("\t\tcanary 1 [0x%llX]\n", (unsigned long long)stk->data[0]);
    for (int i = 0; i < stk->capacity; i++) {
        if (i < stk->size)
            printf("\t\t*[%d] = %lg\n", i, stk->info[i]);
        else
            printf("\t\t [%d] = POIZON\n", i);
    }
    printf("\t\tcanary 2 [0x%llX]\n", (unsigned long long)stk->info[stk->capacity]);
    printf("\t}\n}\n");
}

wrongs stackVerify(stacks_t* stk) {
    FILE* file = fopen(FILE_TXT, "a");

    if (stk == NULL) {
        printfWrongs(STACK_NULL, stk, file);
        fclose(file);
        return STACK_NULL;
    }
    if (stk->data == NULL) {
        printfWrongs(DATA_NULL, stk, file);
        fclose(file);
        return DATA_NULL;
    }
    if (stk->size < 0 || stk->capacity < 0 || stk->capacity < stk->size) {
        printfWrongs(UNDER_FLOW, stk, file);
        fclose(file);
        return UNDER_FLOW;
    }
    if (!isZero(stk->data[0] - canary1) ||
        !isZero(stk->info[stk->capacity] - canary2) ||
        !isZero(stk->canary_stk1 - canary3) ||
        !isZero(stk->canary_stk2 - canary4)) {
        fprintf(file, "dead canaries:\n"
               "IN DATA: [%lf] and [%lf]\n IN STACK: [%lf] and [%lf]\n",
                stk->data[0], stk->info[stk->capacity],
                stk->canary_stk1, stk->canary_stk2);
        printfWrongs(DEAD_CANARY, stk, file);
        fclose(file);
        return DEAD_CANARY;
    }

    unsigned long long local_hash_data = stk->hash_data;
    unsigned long long local_hash_struct = stk->hash_struct;
    stk->hash_data = 0;
    stk->hash_struct = 0;
    stackUpdateHash(stk);

    if (local_hash_data != stk->hash_data || local_hash_struct != stk->hash_struct) {
        fprintf(file, "dead hash:\n"
               "HASH DATA: [%llu] and [%llu]\nHASH STRUCT: [%llu] and [%llu]\n",
                local_hash_data, stk->hash_data,
                local_hash_struct, stk->hash_struct);
        printfWrongs(DEAD_HASH, stk, file);
        fclose(file);
        return DEAD_HASH;
    }

    //stackDump(stk, file);
    fclose(file);
    return ALL_OK;

}

void stackUpdateHash(stacks_t* stk) {
    unsigned long long hash_data = 0;
    unsigned long long hash_struct = 0;
    hash_struct ^= calculateHash(&(stk->data), sizeof(stackElem_t*));
    hash_struct ^= calculateHash(&(stk->info), sizeof(stackElem_t*));
    hash_struct ^= calculateHash(&(stk->size), sizeof(int));
    hash_struct ^= calculateHash(&(stk->capacity), sizeof(int));
    hash_struct ^= calculateHash(&(stk->canary_stk1), sizeof(stackElem_t));
    hash_struct ^= calculateHash(&(stk->canary_stk2), sizeof(stackElem_t));

    hash_data   ^= calculateHash(stk->data, (stk->capacity + 2) * sizeof(stackElem_t));

    stk->hash_struct = hash_struct;
    stk->hash_data = hash_data;
}


unsigned long long calculateHash(const void* memory, int size_memory) {
    const unsigned char* memory_bytes = (const unsigned char*)memory;
    unsigned long long hash = 5381;

    for (int i = 0; i < size_memory; i++) {
        hash = ((hash << 5) + hash) + memory_bytes[i];
    }
    return hash;
}

int isZero(stackElem_t a) {
    return fabs(a) < eps;
}
