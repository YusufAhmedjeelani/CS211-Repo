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

bool test_totalEVs() {
    State aStates[10];
    int res;
    
    aStates[0].electoralVotes = 5;
    aStates[1].electoralVotes = 8;
    aStates[2].electoralVotes = 12;
    aStates[3].electoralVotes = 6;
    aStates[4].electoralVotes = 7;
    aStates[5].electoralVotes = 10;

    printf(" Checking totalEVs() for 5 States:\n");
    res = totalEVs(aStates,5);
    if (res != 38) {
        printf("  individual state EVs are 5, 8, 13, 6, 7\n");
        printf("  expected total EVs = 38, actual total EVs = %d\n",res);
        return 0;
    }

    aStates[0].electoralVotes = 5;
    aStates[1].electoralVotes = 8;
    aStates[2].electoralVotes = 12;
    aStates[3].electoralVotes = 6;
    aStates[4].electoralVotes = 7;
    aStates[5].electoralVotes = 15;
    aStates[6].electoralVotes = 12;
    aStates[7].electoralVotes = 8;
    aStates[8].electoralVotes = 14;
    aStates[9].electoralVotes = 13;
    
    printf(" Checking totalEVs() for 10 States:\n");
    res = totalEVs(aStates,10);
    if (res != 100) {
        printf("  expected total EVs = 100, actual total EVs = %d\n",res);
        return false;
    }

    return true;
}

bool test_totalPVs() {
    State aStates[10];
    int res;
    
    aStates[0].electoralVotes = 5;
    aStates[1].electoralVotes = 8;
    aStates[2].electoralVotes = 12;
    aStates[3].electoralVotes = 6;
    aStates[4].electoralVotes = 7;
    aStates[5].electoralVotes = 10;

    printf(" Checking totalEVs() for 5 States:\n");
    res = totalPVs(aStates,5);
    if (res != 38) {
        printf("  individual state EVs are 5, 8, 13, 6, 7\n");
        printf("  expected total PVs = 38, actual total PVs = %d\n",res);
        return 0;
    }

    aStates[0].electoralVotes = 5;
    aStates[1].electoralVotes = 8;
    aStates[2].electoralVotes = 12;
    aStates[3].electoralVotes = 6;
    aStates[4].electoralVotes = 7;
    aStates[5].electoralVotes = 15;
    aStates[6].electoralVotes = 12;
    aStates[7].electoralVotes = 8;
    aStates[8].electoralVotes = 14;
    aStates[9].electoralVotes = 13;
    
    printf(" Checking totalEVs() for 10 States:\n");
    res = totalPVs(aStates,10);
    if (res != 100) {
        printf("  expected total PVs = 100, actual total PVs = %d\n",res);
        return false;
    }

    return true;
}

bool test_setSettings() {
    bool fastMode;
    bool quietMode;
    int year;
    
    char *fastModeCommand = "";
    char *fastQuietCommand = "";
    char *argTest1[] = {"./app.exe"}; //CHECKING DEFAULT SETTINGS
    char *argTest2[] = {"./app.exe", "-f", "-q"};//CHECKING FAST AND QUIET MODES
    char *argTest3[] = {"./app.exe", "-f", "-q", "-y", "1980"};//CHECKING ALL PARAMETERS
    
    //TEST 1
    printf(" Checking setSettings() for Default commands eg. (./app.exe) \n");
    bool Test1 = setSettings(1, argTest1, &year, &fastMode, &quietMode);
    if(!Test1){
        printf("exepected year = 0, actual year = %d\n", year);
        printf("fastMode = 0 (false), actual = %d\n", fastMode);
        printf("QuietMode = 0 (false), actual = %d\n", quietMode);
        return false;
    }

    //TEST 2
    printf(" Checking setSettings() for Fast and Quiet Modes eg {./app.exe, -f, -q}\n");
    bool Test2 = setSettings(3, argTest2, &year, &fastMode, &quietMode);
    if(!Test2){
        printf("exepected year = 0, actual year = %d\n", year);
        printf("fastMode = 0 (false), actual = %d\n", fastMode);
        printf("QuietMode = 0 (false), actual = %d\n", quietMode);
        return false;
    }

    //TEST 3
    printf(" Checking setSettings() for Fast, Quiet Modes and a Year Parameter eg {./app.exe, -f, -q, -y, int}\n");
    bool Test3 = setSettings(5, argTest3, &year, &fastMode, &quietMode);
    if(!Test3){
        printf("exepected year = 0, actual year = %d\n", year);
        printf("fastMode = 0 (false), actual = %d\n", fastMode);
        printf("QuietMode = 0 (false), actual = %d\n", quietMode);
        return false;
    }
    return true;
}


bool test_inFilename() {
    //Test year 2004
    char fileTest1[250];
    int year = 2004;
    char *correctFile = "data/2004.csv";
    inFilename(fileTest1, year);

    printf(" Checking inFileName() for %s\n", correctFile);
    if(strcmp(fileTest1, correctFile) != 0){
        printf(" Expected data/2004.csv, actual %s\n", fileTest1);
        return false;
    }

    //Test year 1976
    char fileTest2[250];
    int year2 = 1976;
    char *correctFile2 = "data/1976.csv";
    inFilename(fileTest2, year2);

    printf(" Checking inFileName() for %s\n", correctFile2);
    if(strcmp(fileTest2, correctFile2) != 0){
        printf(" Expected data/1976.csv, actual %s\n", fileTest2);
        return false;
    }

    return true;
}

bool test_outFilename() {
    //Test year 2004
    char fileTest1[250];
    int year = 2004;
    char *correctFile = "toWin/2004_win.csv";
    outFilename(fileTest1, year);

    printf(" Checking outFileName() for %s\n", correctFile);
    if(strcmp(fileTest1, correctFile) != 0){
        printf(" Expected toWin/2004_win.csv, actual %s\n", fileTest1);
        return false;
    }

    //Test year 1976
    char fileTest2[250];
    int year2 = 1976;
    char *correctFile2 = "toWin/1976_win.csv";
    outFilename(fileTest2, year2);

    printf(" Checking outFileName() for %s\n", correctFile2);
    if(strcmp(fileTest2, correctFile2) != 0){
        printf(" Expected toWin/1976_win.csv, actual %s\n", fileTest2);
        return false;
    }
    return true;
}

bool test_parseLine() {
    char Test1[250] = "Illinois,IL,21,5350493";
    char Test2[250] = "Indiana,IN,11,2512142";
    State state1;
    State state2;

    //Test for IL 2004
    printf(" Checking parseLine() for Illinois,IL,21,5350493\n");
    bool test1 = parseLine(Test1, &state1);
    if(!test1){
        printf(" expected: true, actual: false\n");
        return false;
    }
    //Test for IN 2004
    printf(" Checking parseLine() for Indiana,IN,11,2512142\n");
    bool test2 = parseLine(Test2, &state2);
    if(!test2){
        printf(" expected: true, actual: false\n");
        return false;
    }

    return true;
}

bool test_readElectionData() {
    State totalStates[51];
    int States = 0;

    //Test 1976
    printf(" Checking readElectionData() with data/1976.csv\n");
    if(!readElectionData("data/1976.csv", totalStates, &States)){
        printf("Failed, invalid data read.\n");
        return false;
    }

    //Test 1968
    printf(" Checking readElectionData() with data/1968.csv\n");
    if(!readElectionData("data/1968.csv", totalStates, &States)){
        printf("Failed, invalid data read.\n");
        return false;
    }

    return true;
}

bool test_minPVsSlow() {
    State aStates[8];
    int szStates = 4;
    int requiredEVs = 11;
    strncpy(aStates[0].name, "State1", sizeof(aStates[0].name));
    strncpy(aStates[0].postalCode, "S1", sizeof(aStates[0].postalCode));
    aStates[0].popularVotes = 10000;
    aStates[0].electoralVotes = 5;

    strncpy(aStates[1].name, "State2", sizeof(aStates[1].name));
    strncpy(aStates[1].postalCode, "S2", sizeof(aStates[1].postalCode));
    aStates[1].popularVotes = 20000;
    aStates[1].electoralVotes = 2;

    strncpy(aStates[2].name, "State3", sizeof(aStates[2].name));
    strncpy(aStates[2].postalCode, "S3", sizeof(aStates[2].postalCode));
    aStates[2].popularVotes = 60000;
    aStates[2].electoralVotes = 9;

    strncpy(aStates[3].name, "State4", sizeof(aStates[3].name));
    strncpy(aStates[3].postalCode, "S4", sizeof(aStates[3].postalCode));
    aStates[3].popularVotes = 40000;
    aStates[3].electoralVotes = 4;

    MinInfo result = minPopVoteAtLeast(aStates, szStates, 0, requiredEVs);
    int expectedPV = 20000;
    if(result.subsetPVs >= expectedPV){
        return true;
    }
    if(result.sufficientEVs){
        return true;
    }
    return false;
}

bool test_minPVsFast() {
    State aStates[8];
    int szStates = 4;
    int requiredEVs = 11;
    strncpy(aStates[0].name, "State1", sizeof(aStates[0].name));
    strncpy(aStates[0].postalCode, "S1", sizeof(aStates[0].postalCode));
    aStates[0].popularVotes = 10000;
    aStates[0].electoralVotes = 5;

    strncpy(aStates[1].name, "State2", sizeof(aStates[1].name));
    strncpy(aStates[1].postalCode, "S2", sizeof(aStates[1].postalCode));
    aStates[1].popularVotes = 20000;
    aStates[1].electoralVotes = 2;

    strncpy(aStates[2].name, "State3", sizeof(aStates[2].name));
    strncpy(aStates[2].postalCode, "S3", sizeof(aStates[2].postalCode));
    aStates[2].popularVotes = 60000;
    aStates[2].electoralVotes = 9;

    strncpy(aStates[3].name, "State4", sizeof(aStates[3].name));
    strncpy(aStates[3].postalCode, "S4", sizeof(aStates[3].postalCode));
    aStates[3].popularVotes = 40000;
    aStates[3].electoralVotes = 4;
    int expectedPV = 20000;
    MinInfo result;
    MinInfo** memo = malloc(sizeof(MinInfo*) * szStates);
    for (int i = 0; i < szStates; i++) {
        memo[i] = malloc(sizeof(MinInfo) * (requiredEVs + 1));
        for (int j = 0; j <= requiredEVs; j++) {
            memo[i][j].subsetPVs = -1; 
        }
    }

    result = minPopVoteAtLeastFast(aStates, szStates, 0, requiredEVs, memo);
    
    if(!result.sufficientEVs){
        return false;
    }

    if(!result.sufficientEVs){
        return false;
    }
    if(result.subsetPVs >= expectedPV){
        return true;
    }

    return false;
}

int main() {
    printf("Welcome to the Popular Vote Minimizer Testing Suite!\n\n");
    
    printf("Testing totalEVs()...\n"); 
    if (test_totalEVs()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing totalPVs()...\n"); 
    if (test_totalPVs()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing setSettings()...\n"); 
    if (test_setSettings()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }
    
    printf("Testing inFilename()...\n"); 
    if (test_inFilename()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing outFilename()...\n"); 
    if (test_outFilename()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing parseLine()...\n"); 
    if (test_parseLine()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing readElectionData()...\n"); 
    if (test_readElectionData()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }
    
    printf("Testing minPopVoteToWin()...\n"); 
    if (test_minPVsSlow()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    printf("Testing minPopVoteToWinFast()...\n"); 
    if (test_minPVsFast()) {
        printf("  All tests PASSED!\n");
    } else {
        printf("  test FAILED.\n");
    }

    return 0;
}
