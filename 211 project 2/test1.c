#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Org_struct {
    char name[20];
    int* prey; //dynamic array of indices  
    int numPrey;
} Org;


void buildWeb(Org* web, int numOrg, int predInd, int preyInd) {
    //TODO: build the web by adding the predator-prey relation to the food web.
    //      Inputs: 
    //          web - a dynamically allocated array of Orgs 
    //          numOrgs - number of organisms = size of web[]
    //          predInd - predator index in web[]; an entry to its prey[] subitem will be added
    //          preyInd - prey index in web[]; will be added to predator's prey[] subitem
    //      Outputs:
    //          web - array is updated and implicitly returned (previously allocated on heap)
    //        
    //      For the predator-prey relation...
    //      (1) if the predator's prey[] array is empty, allocate memory for one index
    //          otherwise, reallocate predator's prey[] array to allow one more index
    //      (2) append the prey index as the last element of the predator's prey[] array 
    //      (3) update the numPrey subitem for the predator appropriately 
    

    Org* temp_pred = &web[predInd];
    Org* temp_prey = &web[preyInd];
    if (predInd >= 0){
        if(temp_pred->prey == NULL) {
            temp_pred->prey = (int*) malloc(sizeof(int));
            temp_pred->prey[0] = preyInd;
            temp_pred->numPrey = 1;
        } 
        else {
            temp_pred->numPrey++;
            int* new_prey = (int*)malloc(temp_pred->numPrey * sizeof(int));

            if (new_prey != NULL) {
                for (int i = 0; i < temp_pred->numPrey - 1; i++) {
                    new_prey[i] = temp_pred->prey[i];
                }
            new_prey[temp_pred->numPrey - 1] = preyInd;
            free(temp_pred->prey);
            temp_pred->prey = new_prey;} 
        }
    }

}

void extinction(Org** web, int* numOrgs, int index) {
    //TODO: remove the organism associated with [index] from web.
    //      Inputs: 
    //          web - a dynamically allocated array of Orgs 
    //          numOrgs - number of organisms = size of web[]
    //          index - organism index in web[] to remove
    //      Outputs:
    //          web - pointer passed-by-pointer; memory address of web array changes due to reallocation
    //          numOrgs - passed-by-pointer; must be decremented since web[] loses an organism
    //
    //      Remember to do the following:
    //      1. remove organism at index from web[] - DO NOT use realloc(), instead...
    //          (a) free any malloc'd memory associated with organism at index; i.e. its prey[] subitem
    //          (b) malloc new space for the array with the new number of Orgs
    //          (c) copy all but one of the old array elements to the new array, 
    //              some require shifting forward to overwrite the organism at index
    //          (d) free the old array
    //          (e) update the array pointer to the new array
    //          (f) update numOrgs
    //      2. remove index from all organsisms' prey[] array subitems - DO NOT use realloc(), instead...
    //          (a) search for index in all organisms' prey[] arrays; when index is found:
    //                [i] malloc new space for the array with the new number of ints
    //               [ii] copy all but one of the old array elements to the new array, 
    //                    keeping the same order some require shifting forward
    //              [iii] free the old array
    //               [iv] update the array pointer to the new array
    //                [v] update the numPrey subitem accordingly
    //          (b) update all organisms' prey[] elements that are greater than index, 
    //              which have been shifted forward in the web array
    //
    //          Edge case: check the size array being malloc'ed; 
    //                     for a web with only one organism and 
    //                     that orgranism goes extinct, 
    //                     instead of malloc'ing an empty array, 
    //                     explicitly set the pointer to NULL;
    //                     see the web[] allocation in main() as an example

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
}

int calc_height(Org* web, int numOrgs, int i){
        int max = 0;
        Org* temp = &web[i];
        for (int i = 0; i < temp->numPrey; i++){
            int prey_index = temp->prey[i];
            int height = 1 + calc_height(web, numOrgs, prey_index);
                if (height > max){
                max = height;
            }
        }
        return max;
    }


int main(void) {

    int numOrgs;
    printf("Welcome to the Food Web Application\n");
    printf("--------------------------------\n");
    printf("Enter number of organisms:\n");
    scanf("%d",&numOrgs);

    Org* web = NULL;
    if(numOrgs > 0) { //Do not malloc an empty array, leave it pointing to NULL
        web = (Org*)malloc(numOrgs*sizeof(Org));
    }
    
    printf("Enter names for %d organisms:\n", numOrgs);
    for (int i = 0; i < numOrgs; ++i) {
        scanf("%s",web[i].name);
        web[i].prey = NULL;
        web[i].numPrey = 0;
    }

    printf("Enter number of predator/prey relations:\n");
    int numRels;
    scanf("%d",&numRels);

    printf("Enter the pair of indices for the %d predator/prey relations\n",numRels);
    printf("the format is [predator index] [prey index]:\n");
    
    int predInd, preyInd;
    for (int i = 0; i < numRels; ++i) {
        scanf("%d %d",&predInd, &preyInd);
        buildWeb(web,numOrgs,predInd,preyInd);
    }
    printf("--------------------------------\n\n");

    printf("Food Web Predators & Prey:\n");
    //TODO: print the Food Web Organisms with what they eat (i.e. prey)
    for(int i = 0; i < numOrgs; ++i){
        Org* temp = &web[i]; //Temprorary way to access organisms
        if(temp->numPrey == 0){
            printf("  %s\n",temp->name); //Prints the name out 
        }//Checks if organism has prey
        else{
            printf("  %s eats ", temp->name);
            for(int i = 0; i < temp->numPrey; i++){
                if(i != temp->numPrey-1){
                printf("%s, ", web[temp->prey[i]].name);}
                else{printf("%s\n", web[temp->prey[i]].name);}
            }//Loops thru prey array of organism
        }//End else branch
    }
    printf("\n");

    printf("Apex Predators:\n");
    //TODO: identify and print the organisms not eaten by any others

    for(int i = 0; i < numOrgs; i++){
        bool Apex_Val = 1;
        Org* temp = &web[i];
        for(int j = 0; j < numOrgs; j++){
            Org* temp2 = &web[j];
            if (i != j && temp2->numPrey > 0){
                for(int k = 0; k < temp2->numPrey; k++){
                    if(temp2->prey[k] == i){
                        Apex_Val = 0;
                        break;
                    }

                }
            }
        }
        if(Apex_Val){
            printf("  %s\n", temp->name);
        }
    }
    printf("\n");

    printf("Producers:\n");
    //TODO: identify and print the organisms that eat no other organisms
        for(int i = 0; i < numOrgs; i++){
            Org* temp = &web[i];
                if(temp->numPrey == 0){
                    printf("  %s\n", temp->name);
                }
        }
    printf("\n");

    printf("Most Flexible Eaters:\n");
    //TODO: identity and print the organism(s) with the most prey
    int prey_count = 0;
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(temp->numPrey > prey_count){
            prey_count = temp->numPrey;
        }    
    }
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(temp->numPrey == prey_count){
            printf("  %s\n", temp->name);
        }    
    }

    printf("\n");

    printf("Tastiest Food:\n");
    //TODO: identity and print organism(s) eaten by the most other organisms

    int* food = (int*)malloc(numOrgs * sizeof(int));
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        for(int j = 0; j < temp->numPrey; j++){
            food[temp->prey[j]]++;
        }
    }
    int eaten_most = 0;
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(food[i] > eaten_most){
            eaten_most = food[i];
        }
    }
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(food[i] == eaten_most){
            printf("  %s\n", temp->name);
        }
    }
    printf("\n");

    printf("Food Web Heights:\n");
    //TODO: calculate and print the length of the longest chain from a 
    //      producer to each organism
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        int temp_height = calc_height(web, numOrgs, i);
        printf("  %s: %d\n",temp->name, temp_height);
    }
    printf("\n");

    printf("Vore Types:\n");
    //TODO: classify all organisms and print each group
    //      (producers, herbivores, omnivores, & carnivores)
    printf("  Producers:\n");
   for(int i = 0; i < numOrgs; i++){
      Org* temp = &web[i];
          if(temp->numPrey == 0){
             printf("    %s\n", temp->name);
        }
    }

    printf("  Herbivores:\n");
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        bool herb = 1;
        for(int j = 0; j < temp->numPrey; j++){
            int prey_value = temp->prey[j];
            if(web[prey_value].numPrey > 0){
                herb = 0;
                break;
            }
        }
        if(herb && temp->numPrey > 0){
            printf("    %s\n", temp->name);
        }
    }
    printf("  Omnivores:\n");
    // Check if the current organism eats both plants (producers) and other organisms (carnivores)
    for(int i = 0; i < numOrgs; i++){
        bool meat = 0;
        bool herb = 0;
        Org* temp = &web[i];
        //EDIT HERE
        for(int j = 0; j < temp->numPrey; j++){
            if(web[temp->prey[j]].numPrey == 0){
            herb = 1;
            break;}
        }//Checks for plants in prey list
        for(int k = 0; k < temp->numPrey; k++){
            if(web[temp->prey[k]].numPrey != 0){
            meat = 1;
            break;}
        }



        //END HERE
        if(meat && herb){
            printf( "    %s\n", temp->name);
        }

    }//END MAIN OUTERLIIP

    printf("  Carnivores:\n");
   for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        bool meat = 1;
        for(int j = 0; j < temp->numPrey; j++){
            int prey_value = temp->prey[j];
            if(web[prey_value].numPrey == 0){
                meat = 0;
                break;
            }
        }
        if(meat && temp->numPrey > 0){
            printf("    %s\n", temp->name);
        }
    }

    printf("\n");

    printf("--------------------------------\n");
    int extInd;
    printf("Enter extinct species index:\n");
    scanf("%d",&extInd);
    printf("Species Extinction: %s\n", web[extInd].name);
    extinction(&web,&numOrgs,extInd);
    printf("--------------------------------\n\n");


    printf("UPDATED Food Web Predators & Prey:\n");
    //TODO: print the UPDATED Food Web Organisms with what they eat (i.e. prey), AFTER THE EXTINCTION
    for(int i = 0; i < numOrgs; ++i){
        Org* temp = &web[i]; //Temprorary way to access organisms
        if(temp->numPrey == 0){
            printf("  %s\n",temp->name); //Prints the name out 
        }//Checks if organism has prey
        else{
            printf("  %s eats ", temp->name);
            for(int i = 0; i < temp->numPrey; i++){
                if(i != temp->numPrey-1){
                printf("%s, ", web[temp->prey[i]].name);}
                else{printf("%s\n", web[temp->prey[i]].name);}
            }//Loops thru prey array of organism
        }//End else branch
    }
    printf("\n");

    printf("UPDATED Apex Predators:\n");
    //TODO: AFTER THE EXTINCTION, identify and print the organisms not eaten by any other
    printf("\n");

    printf("UPDATED Producers:\n");
    //TODO: AFTER THE EXTINCTION, identify and print the organisms that eat no other organisms
    printf("\n");

    printf("UPDATED Most Flexible Eaters:\n");
    //TODO: AFTER THE EXTINCTION, identity and print the organism(s) with the most prey
    printf("\n");

    printf("UPDATED Tastiest Food:\n");
    //TODO: AFTER THE EXTINCTION, identity and print organism(s) eaten by the most other organisms
    printf("\n");

    printf("UPDATED Food Web Heights:\n");
    //TODO: AFTER THE EXTINCTION, calculate and print the length of the longest chain from a 
    //      producer to each organism
    printf("\n");

    printf("UPDATED Vore Types:\n");
    //TODO: AFTER THE EXTINCTION, classify all organisms and print each group
    //      (producers, herbivores, omnivores, & carnivores)
    printf("\n");
    printf("--------------------------------\n");

    //TODO: make sure to free all malloc'd memory to prevent potential leaks

    return 0;
}
