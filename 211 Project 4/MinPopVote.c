//Yusuf Ahmedjeelani
//CS 211 Fall 23
//Professor Reckinger
//Project 4
//Popular Vote Minimizer
//Using file data and recursive functions calculate the least
//Number of popular votes to win the presidency
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "MinPopVote.h"

bool setSettings(int argc, char** argv, int* year, bool* fastMode, bool* quietMode){
    *year = 0;
    *fastMode = false;
    *quietMode = false;
    int input = 0;
    bool Valid = false;

    if (argc == 1){
    return true;
    }//Checks for default arguements
    for (int i = 1; i < argc; i++){
        if((strcmp(argv[i], "-y") == 0)){
            input = atoi(argv[i+1]);
            if((input >= 1828) && (input <= 2020) && ((input % 4) == 0)){
            *year = input;
            Valid = true;
            }//Check for valid year input
            else{
                *year = 0;
            }
            i++;
        }//Check year arguement
        else if((strcmp(argv[i], "-f") == 0)){
            *fastMode = true;
            Valid = true;
        }//Check fastMode
        else if((strcmp(argv[i], "-q") == 0)){
            *quietMode = true;
            Valid = true;
        }//Check quietMode 
        else{
            return false;
        }//Error check invalid arguement
    }//Loop through arguements
    return Valid;
}

void inFilename(char* filename, int year) {
    snprintf(filename, 255, "data/%d.csv", year);
}

void outFilename(char* filename, int year) {
   snprintf(filename, 255, "toWin/%d_win.csv", year);
}

bool parseLine(char* line, State* myState) {
   int commaCount = 0;
   int lenLine = strlen(line);
   char* tokenLine;

   if(line[lenLine - 1] == '\n'){
        line[lenLine - 1] = '\0';
   }//Removes new lines

   for(int i = 0; i < lenLine; i++){
        if(line[i] == ','){
            commaCount++;
        }//Check for commas
    }//Traverse the chars in line

    if(commaCount != 3){
        return false;
    }//Check for invalid format

    else{
    tokenLine = strtok(line, ",");
    strcpy(myState->name, tokenLine);
    tokenLine = strtok(NULL, ",");
    strcpy(myState->postalCode, tokenLine);
    tokenLine = strtok(NULL, ",");
    myState->electoralVotes = atoi(tokenLine);
    tokenLine = strtok(NULL, ",");
    myState->popularVotes = atoi(tokenLine);
    return true;
    }//Has 3 commas and matches the correct format 

}

bool readElectionData(char* filename, State* result, int* nStates) {
    *nStates = 0;
    char fileLine[250];
    FILE* data = fopen(filename, "r");
    if(data == NULL){
        return false;
    }//Checks for empty file

    while(!feof(data)){
        if(fgets(fileLine, 150, data) != NULL){
            if(parseLine(fileLine, &(result[*nStates]))){
            (*nStates)++;
            }//Checks line is proper format
        }//Grabs line from file
    }//Go through entire file
    fclose(data); //Close file
    return true;
}

int totalEVs(State* states, int szStates) {
    int eVotes = 0;
    for(int i = 0; i < szStates; i++){
        eVotes += states[i].electoralVotes;
    }//Loops through states
    return eVotes;
}

int totalPVs(State* states, int szStates) {
    int pVotes = 0;
    for(int i = 0; i < szStates; i++){
        pVotes += states[i].popularVotes;
    }//Loops through states
    return pVotes;
}

MinInfo minPopVoteAtLeast(State* states, int szStates, int start, int EVs) {
    MinInfo withCurrState;

    if(EVs <= 0){
        withCurrState.szSomeStates = 0; //Number of states
        withCurrState.subsetPVs = 0; //Popular votes needed for selection of states
        withCurrState.sufficientEVs = true;
        return withCurrState;
    }//Base Case (Electoral votes are 0)

    if(start == szStates){
        withCurrState.szSomeStates = 0;
        withCurrState.subsetPVs = 0;
        withCurrState.sufficientEVs = false;
        return withCurrState;
    }//Include all states but EV not reached

    MinInfo noCurrState; //Does not include current state
    withCurrState = minPopVoteAtLeast(states, szStates, start + 1, EVs-states[start].electoralVotes); //Recursively call function
    withCurrState.someStates[withCurrState.szSomeStates] = states[start];
    withCurrState.szSomeStates++;
    withCurrState.subsetPVs += ((states[start].popularVotes/2) + 1); //Calculate popular votes of specific states
    noCurrState = minPopVoteAtLeast(states, szStates, start + 1, EVs);  //Recursively call function without current state

    if(noCurrState.sufficientEVs && (noCurrState.subsetPVs < withCurrState.subsetPVs)){
        return noCurrState;
    }//Return EV without current state
    else{
        return withCurrState;
    }//Return EV with current state
}

MinInfo minPopVoteToWin(State* states, int szStates) {
    int totEVs = totalEVs(states,szStates);
    int reqEVs = totEVs/2 + 1; // required EVs to win election
    return minPopVoteAtLeast(states, szStates, 0, reqEVs);
}

MinInfo minPopVoteAtLeastFast(State* states, int szStates, int start, int EVs, MinInfo** memo) {
    MinInfo withCurrState;

    if(EVs <= 0){
        withCurrState.szSomeStates = 0; //Number of states
        withCurrState.subsetPVs = 0; //Popular votes needed for selection of states
        withCurrState.sufficientEVs = true;
        return withCurrState;
    }//Base Case (Electoral votes are 0)

    if(start == szStates){
        withCurrState.szSomeStates = 0;
        withCurrState.subsetPVs = 0;
        withCurrState.sufficientEVs = false;
        return withCurrState;
    }//Include all states but EV not reached

    if(memo[start][EVs].subsetPVs >= 0){
        return memo[start][EVs];
    }// Return the memoized result

    MinInfo noCurrState;
    withCurrState = minPopVoteAtLeastFast(states, szStates,start+1, EVs-states[start].electoralVotes, memo); //Recursively call function
    withCurrState.someStates[withCurrState.szSomeStates] = states[start];
    withCurrState.szSomeStates++;
    withCurrState.subsetPVs += ((states[start].popularVotes/2) + 1);
    noCurrState = minPopVoteAtLeastFast(states, szStates,start+1, EVs, memo);  // Calculate the result with the current state excluded

    if(noCurrState.sufficientEVs && (noCurrState.subsetPVs < withCurrState.subsetPVs)){
        memo[start][EVs] = noCurrState;
        return noCurrState;
    }//Return EV without current state
    else{
        memo[start][EVs] = withCurrState;
        return withCurrState;
    }//Return EV with current state
}

MinInfo minPopVoteToWinFast(State* states, int szStates) {
    int totEVs = totalEVs(states,szStates);
    int reqEVs = totEVs/2 + 1; // required EVs to win election

    MinInfo** memo = (MinInfo**)malloc((szStates+1)*sizeof(MinInfo*));
    for (int i = 0; i < szStates+1; ++i) {
        memo[i] = (MinInfo*)malloc((reqEVs+1)*sizeof(MinInfo));
        for (int j = 0; j < reqEVs+1; ++j) {
            memo[i][j].subsetPVs = -1;
        }
    }//Loop through states
    MinInfo res = minPopVoteAtLeastFast(states, szStates, 0, reqEVs, memo);
    for(int i = 0; i < szStates + 1; i++){
        free(memo[i]);//Free each invidual malloc
    }//Loop through states
    free(memo);
    return res;
}

bool writeSubsetData(char* filenameW, int totEVs, int totPVs, int wonEVs, MinInfo toWin) {
    FILE* outputData = fopen(filenameW, "w");
    if(outputData == NULL){
        return false;
    }//Error check file createion
    fprintf(outputData, "%d, %d, %d, %d\n", totEVs, totPVs, wonEVs, toWin.subsetPVs);

    for (int i = toWin.szSomeStates-1; i >= 0; i--){
        fprintf(outputData, "%s,%s,%d,%d\n",toWin.someStates[i].name, toWin.someStates[i].postalCode,toWin.someStates[i].electoralVotes, ((toWin.someStates[i].popularVotes)/2)+1);
    }//Loop through states to print out data
    fclose(outputData);
    return true;
}
