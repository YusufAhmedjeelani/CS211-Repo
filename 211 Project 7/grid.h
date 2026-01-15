//-------------------------------------------------
// TODO:  Write file header.
//Yusuf Ahmedjeelani
//CS211 Scott Reckinger
//Fall 2023
//Project 6

/* Use the grid class and it's function to create a maze
   Use GDB and breakpoints to solve the move and find the 
   Solution strings
*/
#pragma once

#include <iostream>
#include <exception>
#include <stdexcept>
#include <algorithm>

using namespace std;

template<typename T>
class Grid {
private:
  struct ROW {
    T*  Cols;     // array of column elements
    size_t NumCols;  // total # of columns (0..NumCols-1)
  };

  ROW* Rows;     // array of ROWs
  size_t  NumRows;  // total # of rows (0..NumRows-1)
    
public:
  //
  // default constructor:
  //
  // Called automatically by to construct a 4x4 Grid. 
  // All elements initialized to default value of T.
  //
  Grid() {
    Rows = new ROW[4];  // 4 rows
    NumRows = 4;

    // initialize each row to have 4 columns:
    for (size_t r = 0; r < NumRows; ++r) {
      Rows[r].Cols = new T[4];
      Rows[r].NumCols = 4;

      // initialize the elements to their default value:
      for (size_t c = 0; c < Rows[r].NumCols; ++c) {
        Rows[r].Cols[c] = T();  // default value for type T:
      }
    }
  }

  Grid(size_t R, size_t C) {
    //-------------------------------------------------
        Rows = new ROW[R]; 
        NumRows = R;

        for (size_t r = 0; r < NumRows; ++r) {
            Rows[r].Cols = new T[C];
            Rows[r].NumCols = C;

            for (size_t c = 0; c < Rows[r].NumCols; ++c) {
                Rows[r].Cols[c] = T();
            }// loop thru columns
        }//loop thru rows
  }
    
  virtual ~Grid() {
    for(size_t r = 0; r < NumRows; ++r){
            delete[] Rows[r].Cols; //Delete rows
        }//Loop thru rows
        delete[] Rows;
  }

  Grid(const Grid<T>& other){
        this->Rows = new ROW[other.NumRows];  //Set new rows
        this->NumRows = other.NumRows; //Set new amount of rows

        for (size_t r = 0; r < other.NumRows; ++r) {
            size_t other_numcols = other.Rows[r].NumCols;

            this->Rows[r].Cols = new T[other_numcols]; //mem alloc space for new cols
            this->Rows[r].NumCols = other_numcols;

            for (size_t c = 0; c < other_numcols; ++c) {
                this->Rows[r].Cols[c] = other.Rows[r].Cols[c];
            }//Loop thru columns
        }//loop thru rows
  
  }
    
  Grid& operator=(const Grid& other) {
     if(this == &other){
            return *this;
        }//Error Checking
        
        for (size_t r = 0; r < NumRows; ++r) {
            delete[] Rows[r].Cols; //Deletes cols
        }//Loop thru rows
        delete[] Rows; //Deletes rows
        
        this->Rows = new ROW[other.NumRows];  //Set new rows
        this->NumRows = other.NumRows; //Set new amount of rows
        
        for (size_t r = 0; r < other.NumRows; ++r) {
            size_t other_numcols = other.Rows[r].NumCols;
            
            this->Rows[r].Cols = new T[other_numcols]; //mem alloc space for new cols
            this->Rows[r].NumCols = other_numcols;
            
            for (size_t c = 0; c < other_numcols; ++c) {
                this->Rows[r].Cols[c] = other.Rows[r].Cols[c];
            }//Loop thru coluns
        }//Loop through rows
        return *this; //Return specific object 
  }

  size_t numrows() const {  
    return NumRows;  
  }
  
  size_t numcols(size_t r) const {
    if(r <= NumRows){
            return Rows[r].NumCols;
    }//Check for columns in a specific row
    // else{
    //         throw out_of_range("Invalid row index");
    // }//Error checking

  }

  size_t size() const {
      size_t totalSize = 0;
        for (size_t r = 0; r < NumRows; ++r){
            totalSize += Rows[r].NumCols; //increment counter
        }//Loop through the rows
        return totalSize;
  }

  T& operator()(size_t r, size_t c) {

        if(r >= NumRows || r < 0){
            throw out_of_range("Grid index out of range");
        }//Error checking
        if(c >= Rows[r].NumCols || c < 0){
          throw out_of_range("Grid index out of range");
        }
      return Rows[r].Cols[c];
  }

  void _output() {
      
      for (size_t r = 0; r < NumRows; ++r) {
         cout << "| ";
            for (size_t c = 0; c < Rows[r].NumCols; ++c) {
                cout << Rows[NumRows-r-1].Cols[c] << " | ";
            }
            cout << endl;
        }
  }
};
