#include "stack.h"

// TODO: build script

int main() {
    stacks_t stk1;

    STACK_INIT(stk1, 3);
    for (stackElem_t i = 0; i < 10; i++) {
        stackPush(&stk1, i);
        stackDump(&stk1);
    }
    for (int j = 0; j < 3; j++) {
        stackPop(&stk1);
    }
        stackPop(&stk1);
        stackPop(&stk1);
        stackPop(&stk1);

    printf("destroying...\n\n");
    stackDestruct(&stk1);
}


