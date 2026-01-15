/*Yusuf Ahmedjeelani
 CS 211
 Project 2
 Using structs, pointers and Arrays, construct
 a food chain that has organisms and their
 prey chains as an array of integers
 that can have an organism be removed or go
 extinct which changes the food web to not
 include the selected organism
*/




#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Org_struct {
    char name[20];
    int* prey; //dynamic array of indices  
    int numPrey;
} Org;


void buildWeb(Org* web, int numOrg, int predInd, int preyInd) {
    Org* temp_pred = &web[predInd];//Creates temp org structs for predator and prey
    Org* temp_prey = &web[preyInd];
    if (predInd >= 0){
        if(temp_pred->prey == NULL) {
            temp_pred->prey = (int*) malloc(sizeof(int));
            temp_pred->prey[0] = preyInd;
            temp_pred->numPrey = 1;
        } //Checks if the prey list is null
        else {
            temp_pred->numPrey++;
            int* new_prey = (int*)malloc(temp_pred->numPrey * sizeof(int));

            if (new_prey != NULL) {
                for (int i = 0; i < temp_pred->numPrey - 1; i++) {
                    new_prey[i] = temp_pred->prey[i];
                }//Creates a new prey list with the old values plus new one
            new_prey[temp_pred->numPrey - 1] = preyInd;
            free(temp_pred->prey);
            temp_pred->prey = new_prey;
            } 
        }//If the prey list is not null
    }
    
}

void extinction(Org** web, int* numOrgs, int index) {
    if (*numOrgs <= 1) {
        free((*web)->prey); 
        free((*web)[index].prey);
        free(*web);         
        *web = NULL;        
        (*numOrgs) = 0;   
        return;
    }//Frees items in web and sets pointer to NULL

    free((*web)[index].prey);
    Org* temp = (Org*)malloc((*numOrgs - 1) * sizeof(Org)); //Allocates mem
    int temp_orgs = 0;

    for (int i = 0; i < *numOrgs; i++){
        if (i != index) {
            temp[temp_orgs] = (*web)[i];
            temp_orgs++;
        }
    }//Copies over items to new index

    free(*web);
    (*web) = temp; //Reassigns web name
    (*numOrgs)--;

    for (int i = 0; i < *numOrgs; i++) {
        for (int j = 0; j < (*web)[i].numPrey; j++){
            if ((*web)[i].prey[j] == index){
                if ((*web)[i].numPrey == 1){
                    (*web)[i].numPrey = 0;
                    (*web)[i].prey = NULL;
                }
                else{
                    int* tempArr;
                    tempArr = malloc(sizeof(int)*((*web)[i].numPrey - 1));
                    int temp_orgs = 0; 

                    for (int k = 0; k < (*web)[i].numPrey; k++){
                        if ((*web)[i].prey[k] != index){
                            tempArr[temp_orgs] = (*web)[i].prey[k];
                            temp_orgs++;
                        }//If the prey is not extinct
                    }
                    free((*web)[i].prey);
                    (*web)[i].prey = tempArr;
                    ((*web)[i].numPrey)--;
                }//Adds prey minus extinct back to web
            }//Checks for extinct index
        }//loops through prey list
    }//Loops through orgs in web

    for (int i = 0; i < *numOrgs; i++){
        for (int j = 0; j < (*web)[i].numPrey; j++){
            if ((*web)[i].prey[j] > index){
                ((*web)[i].prey[j])--;
            }//Decrements prey greater than index by 1
        }//loops through prey list
    }//Loops through orgs in web
    

}//END FUNCTION

int calc_height(Org* web, int numOrgs, int i){
        int max = 0;
        Org* temp = &web[i]; //Temp org struct
        for (int i = 0; i < temp->numPrey; i++){
            int prey_index = temp->prey[i];
            int height = 1 + calc_height(web, numOrgs, prey_index);
                if (height > max){
                max = height;//BASE CASE
            }//Calls the function again to check each "level"
        }//Loops through the prey list
        return max;
    }




void print_web(Org* web, int numOrgs){
    for(int i = 0; i < numOrgs; ++i){
        Org* temp = &web[i]; //Temp org struct
        if(temp->numPrey == 0){
            printf("  %s\n",temp->name); //Prints the name out 
        }//Checks if organism has prey
        else{
            printf("  %s eats ", temp->name);
            for(int i = 0; i < temp->numPrey; i++){
                if(i != temp->numPrey-1){
                printf("%s, ", web[temp->prey[i]].name);}//Prints middle names
                else{printf("%s\n", web[temp->prey[i]].name);}//prints last animal name
            }//Loops through prey
        }//loops through orgs
    }
}

void print_apex(Org* web, int numOrgs){
    for(int i = 0; i < numOrgs; i++){
        bool Apex_Val = 1;
        Org* temp = &web[i];//Temp org struct
        for(int j = 0; j < numOrgs; j++){
            Org* temp2 = &web[j];
            if (i != j && temp2->numPrey > 0){
                for(int k = 0; k < temp2->numPrey; k++){
                    if(temp2->prey[k] == i){
                        Apex_Val = 0;
                        break;
                    }//Checks if orgs are in each others prey lists

                }//Loops through prey
            }//Checks for a non empty prey
        }//Loops through all orgs again
        if(Apex_Val){
            printf("  %s\n", temp->name);
        }
    }//Loops through all orgs
}

void print_producer(Org* web, int numOrgs){
    for(int i = 0; i < numOrgs; i++){
       Org* temp = &web[i];
            if(temp->numPrey == 0){
                printf("  %s\n", temp->name);
            }//Checks if prey list is empty
    }   
}

void print_flex_eaters(Org* web, int numOrgs){
     int prey_count = 0;
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(temp->numPrey > prey_count){
            prey_count = temp->numPrey;
        } //Finds highest num or prey
    }//Loops through organisms
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        if(temp->numPrey == prey_count){
            printf("  %s\n", temp->name);
        }    //finds org who has the same # prey as prey count
    }//Loops through organisms
}

void print_tastiest(Org* web, int numOrgs){
        int* food = (int*)malloc(sizeof(int)*numOrgs);
        for (int i = 0; i < numOrgs; i++){
            food[i] = 0;
            }
            for (int i = 0; i < numOrgs; i++){
                Org* temp = &web[i];
                for(int k = 0; k < web[i].numPrey; k++){
                    food[temp->prey[k]]++;
                }//Loops through prey list and increments counter
            }//Loops through organisms again 
            int eaten_most = 0;
            for (int i = 0; i < numOrgs; i++){
                if(food[i] > eaten_most){
                    eaten_most = food[i];
                }//Checks appereances of organism against eaten most
            }//Loops through organisms
            for (int i = 0; i < numOrgs; i++){
                Org* temp = &web[i];
                if (food[i] == eaten_most){
                    printf("  %s\n", temp->name);
                }//If the orgs food num matches eaten most then true
            }//Loops through organisms
        free(food);
}

void print_heights(Org* web, int numOrgs){
        for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        int temp_height = calc_height(web, numOrgs, i);//Calls function
        printf("  %s: %d\n",temp->name, temp_height);
    }//Loops through organisms
}
void print_vore(Org* web, int numOrgs){
     
    printf("  Producers:\n");
   for(int i = 0; i < numOrgs; i++){
      Org* temp = &web[i];
          if(temp->numPrey == 0){
             printf("    %s\n", temp->name);
        }
    }//Loops through organisms

    printf("  Herbivores:\n");
    for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        bool herb = 1;
        for(int j = 0; j < temp->numPrey; j++){
            int prey_value = temp->prey[j];
            if(web[prey_value].numPrey > 0){
                herb = 0;
                break;
            }//Checks for the prey it eats are NOT plants
        }//Loops through prey list
        if(herb && temp->numPrey > 0){
            printf("    %s\n", temp->name);
        }
    }//Loops through organisms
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
        }//Checks for animals in the prey lists

        if(meat && herb){
            printf( "    %s\n", temp->name);
        }

    }//Loops through organisms

    printf("  Carnivores:\n");
   for(int i = 0; i < numOrgs; i++){
        Org* temp = &web[i];
        bool meat = 1;
        for(int j = 0; j < temp->numPrey; j++){
            int prey_value = temp->prey[j];
            if(web[prey_value].numPrey == 0){
                meat = 0;
                break;
            }//Checks for plants in prey list
        }
        if(meat && temp->numPrey > 0){
            printf("    %s\n", temp->name);
        }
    }//Loops through organisms
}



int main(void) {

    int numOrgs;
    printf("Welcome to the Food Web Application\n");
    printf("--------------------------------\n");
    printf("Enter number of organisms:\n");
    scanf("%d",&numOrgs);

    Org* web = NULL;
    if(numOrgs > 0) { 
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

    print_web(web, numOrgs);
    printf("\n");

    printf("Apex Predators:\n");
    print_apex(web, numOrgs);
    printf("\n");

    printf("Producers:\n");
    print_producer(web,numOrgs);
    printf("\n");

    printf("Most Flexible Eaters:\n");

    print_flex_eaters(web, numOrgs);

    printf("\n");

    printf("Tastiest Food:\n");
    print_tastiest(web, numOrgs);
    printf("\n");

    printf("Food Web Heights:\n");
    print_heights(web, numOrgs);
    printf("\n");

    printf("Vore Types:\n");

    print_vore(web, numOrgs);

    printf("\n");

    printf("--------------------------------\n");

    int extInd;
    printf("Enter extinct species index:\n");
    scanf("%d",&extInd);
    printf("Species Extinction: %s\n", web[extInd].name);
    extinction(&web,&numOrgs,extInd);
    printf("--------------------------------\n\n");


    printf("UPDATED Food Web Predators & Prey:\n");

    print_web(web, numOrgs);
    printf("\n");

    printf("UPDATED Apex Predators:\n");

    print_apex(web, numOrgs);
    printf("\n");

    printf("UPDATED Producers:\n");

    print_producer(web,numOrgs);

    printf("\n");

    printf("UPDATED Most Flexible Eaters:\n");

    print_flex_eaters(web, numOrgs);
    
    printf("\n");

    printf("UPDATED Tastiest Food:\n");

        print_tastiest(web, numOrgs);
    printf("\n");

    printf("UPDATED Food Web Heights:\n");

    printf("\n");

    printf("UPDATED Vore Types:\n");

    print_vore(web, numOrgs);

    printf("\n");
    printf("--------------------------------\n");

    for(int i = 0; i < numOrgs; i++){
        free(web[i].prey);
    }
    free(web);
    
    return 0;
}
