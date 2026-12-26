#include "Dynamic2DArr.h"


void setup() {
  // Put setup code here; this function runs once.

  Serial.begin(9600);

  // Create 4-rows 3-cols 2D array for doubles
  // (The default values will be 7.)
  Dynamic2DArr<double> dynX(4, 3);

  // Copilot comment: dispArr() prints the current array through direct indexing.
  // Display the array using indexing.
  dynX.dispArr();

  // Copilot comment: check2DArr() demonstrates access through getRowsCnt(),
  // getColsCnt(), and getVal().
  // Display the array using getters.
  check2DArr(dynX);

  // Fill the array with data.
  dynX.setVal(0, 0, 11);  dynX.setVal(0, 1, 12);  dynX.setVal(0, 2, 13); 
  dynX.setVal(1, 0, 21);  dynX.setVal(1, 1, 22);  dynX.setVal(1, 2, 23); 
  dynX.setVal(2, 0, 31);  dynX.setVal(2, 1, 32);  dynX.setVal(2, 2, 33); 
  dynX.setVal(3, 0, 41);  dynX.setVal(3, 1, 42);  dynX.setVal(3, 2, 43); 

  // Display the array using indexing.
  dynX.dispArr();

  // Display the array using getters.
  check2DArr(dynX);

}

void loop() {
  // Put main loop code here; this function runs repeatedly.

}

template <typename T> 
void check2DArr(Dynamic2DArr<T> &dynArr)
{
  Serial.println(F("FUNCTION check2D()"));
  
  int rows = dynArr.getRowsCnt();
  int cols = dynArr.getColsCnt();

  for(int i = 0; i < rows; i++)
  {
    for(int j = 0; j < cols; j++)
    {
      Serial.print(dynArr.getVal(i,j));
      Serial.print(F("; "));
    }
    Serial.println();
  } 
}
