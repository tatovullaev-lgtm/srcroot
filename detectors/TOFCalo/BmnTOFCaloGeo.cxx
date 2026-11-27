

#include <iostream>

#include "BmnTOFCaloGeo.h"
#include "FairGeoNode.h"
#include <iostream>

using std::cout;
using std::endl;

// -----   Default constructor   -------------------------------------------
BmnTOFCaloGeo::BmnTOFCaloGeo() {
  // Constructor
  fName="TOFCalo";
  maxSectors=10;
  maxModules=100;
 }
// -------------------------------------------------------------------------

const char* BmnTOFCaloGeo::getModule2Name(Int_t q) {
  // Returns the module name of muo number m

  sprintf(mod2Name,"TOFCalo0%i",q+1);
  return mod2Name;
  cout << "MOD2NAME: " << mod2Name << endl;
}

const char* BmnTOFCaloGeo::getEle2Name(Int_t q) {
  // Returns the element name of muo number m
 
  sprintf(ele2Name,"s%i",q+1);
  return ele2Name;
  cout << "ELE2NAME: " << ele2Name << endl;
}
