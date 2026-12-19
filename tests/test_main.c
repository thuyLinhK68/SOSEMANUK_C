#include "test.h"
unsigned total=0,failed=0;
int main(int argc,char **argv) {
    struct { const char *name; void (*run)(void); } groups[]={
        {"math",test_math},{"key_setup",test_key_setup},{"iv_setup",test_iv_setup},
        {"lfsr",test_LFSR},{"fsm",test_fsm},{"gen_key_stream",test_gen_key_stream},
        {"system",test_system}
    };
    int selected=0;
    if(argc>2) return 2;
    for(size_t i=0;i<sizeof groups/sizeof groups[0];++i) {
        if(argc==1 || strcmp(argv[1],groups[i].name)==0) {
            selected=1; printf("\n=== %s ===\n",groups[i].name); groups[i].run();
        }
    }
    if(!selected) { fprintf(stderr,"Unknown test group: %s\n",argv[1]); return 2; }
    printf("\nTOTAL: %u | PASS: %u | FAIL: %u\n",total,total-failed,failed);
    return failed ? 1:0;
}
