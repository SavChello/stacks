typedef double stackElem_t;
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <ctype.h>
#include <sys/stat.h>

#define STACK_DEBUG

#ifdef STACK_DEBUG
#define ON_DBG(...) __VA_ARGS__
#else
#define ON_DBG(...)
#endif

// TODO: codestyle, enums mangling
enum wrongs {
    ALL_OK,
    OVER_FLOW,
    UNDER_FLOW,
    POIZON_BEFORE_END,
    STACK_NULL,
    DATA_NULL,
    USE_AFTER_FREE,
    WRONG_TYPE,
    DEAD_CANARY,
    DEAD_HASH
};

struct stacks_t {
	// TODO: codestyle
    stackElem_t canary_stk1;

    #ifdef STACK_DEBUG
    const char* file;
    const char* name;
    int line;
    #endif

    stackElem_t* data;
    stackElem_t* info;
    int size;
    int capacity;

    unsigned long long hash_data;
    unsigned long long hash_struct;
    stackElem_t canary_stk2;
};

// TODO: use CAPS for consts
const stackElem_t canary1 = 0xC0FFEE;
const stackElem_t canary2 = 0xEB1DEDA;
const stackElem_t canary3 = 0xC0FFEEBAD;
const stackElem_t canary4 = 0xDED;
const stackElem_t eps = 1e-6;

#define ASSERT_OK(stk) assert(stackVerify(stk) == ALL_OK)
#define POIZON NAN
// TODO: what is camp?
#define STACK_INIT(stk, camp) stackInit(&stk, camp ON_DBG(, __FILE__, #stk, __LINE__))
#define FILE_TXT "logs.txt"


wrongs              stackPush(stacks_t* stk, stackElem_t elem);
wrongs              stackExpansion(stacks_t* stk);
void                stackDecrease(stacks_t* stk);
// TODO: codestyle
bool                is_poizon(stackElem_t elem);
stackElem_t         stackPop(stacks_t* stk);
wrongs              stackDestruct(stacks_t* stk);
wrongs              stackFillPoizon(stacks_t* stk, int start_fill, int end_fill);
wrongs              stackInit(stacks_t* stk, int capacity ON_DBG(, const char* filename, const char* var_name, int line));
void                printfWrongs(enum wrongs wrong, stacks_t* stk, FILE* file);
void                stackDump(stacks_t* stk);
wrongs              stackVerify(stacks_t* stk);
void                stackUpdateHash(stacks_t* stk);
unsigned long long  calculateHash(const void* memory, int size_memory);
int                 isZero(stackElem_t a);
