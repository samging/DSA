/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findDisappearedNumbers(int* nums, int numsSize, int* returnSize) {
    int lastval = 0;
    int* pol = malloc(sizeof(int) * numsSize);
    bool found = false;
    
    for(int i = 1; i <= numsSize; i++){
        for(int iterseq = 0; iterseq < numsSize; iterseq++){
            found = false;
            
            if(nums[iterseq] == i){
                found = true;
                break;
            }
            
            if(!found && (iterseq == numsSize -1)){
                    pol[lastval] = i;
                    lastval++;
            }
            
        }
    }

    *returnSize = lastval;
    return pol;
}
