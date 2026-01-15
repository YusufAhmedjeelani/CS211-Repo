#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


int main(){
    if (index >= 0 && index < *numOrgs){
        if ((*web)[index].numPrey == 0){
            free((*web)[index].prey);
            (*web)[index].prey = NULL;
        }
        for (int i = 0; i < *numOrgs; i++){
            if (i != index && (*web)[i].numPrey > 0){
                int preyIndex = -1;
                for (int j = 0; j < (*web)[i].numPrey; j++){
                    if ((*web)[i].prey[j] == index){
                        preyIndex = j;
                        break;
                    }
                }
                if (preyIndex != -1){
                    for (int k = preyIndex; k < (*web)[i].numPrey - 1; k++) {
                        (*web)[i].prey[k] = (*web)[i].prey[k + 1];
                    }
                    (*web)[i].numPrey--;
                    (*web)[i].prey = (int*)realloc((*web)[i].prey, (*web)[i].numPrey * sizeof(int));
                }
            }
        }    
        for (int i = index; i < *numOrgs - 1; i++){
            (*web)[i] = (*web)[i + 1];
        }
        (*numOrgs)--;
        if (*numOrgs == 0){
            free(*web);
            *web = NULL;
        }
        else {
            *web = (Org*)realloc(*web, (*numOrgs) * sizeof(Org));
        }
    }




    return 0;
}