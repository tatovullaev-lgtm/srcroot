/*************************************************************************************
 *
 *         Class BmnTOFCaloContFact
 *         
 *  Adopted for BMN by:  Nikita Lashmanov,  Andrey Dryuk
 *  e-mail:  nikita10630@mail.ru,  andredryuk@gmail.com
 *  Version:  20.12.2020  
 *
 ************************************************************************************/

using namespace std;
#include "BmnTOFCaloContFact.h"
#include "FairRuntimeDb.h"
#include "FairParRootFileIo.h"
#include "FairParAsciiFileIo.h"
#include "BmnTOFCaloGeoPar.h"
#include <iostream>
#include <iomanip>

static BmnTOFCaloContFact gBmnTOFCaloContFact;

BmnTOFCaloContFact::BmnTOFCaloContFact() {
  // Constructor (called when the library is loaded)
  fName="BmnTOFCaloContFact";
  fTitle="Factory for parameter containers in libTOFCalo";
  setAllContainers();
  FairRuntimeDb::instance()->addContFactory(this);
}

void BmnTOFCaloContFact::setAllContainers() {
  /** Creates the Container objects with all accepted contexts and adds them to
   *  the list of containers for the BD1 library.*/

    FairContainer* t= new FairContainer("BmnTOFCaloGeoPar",
                                          "TOFCalo Geometry Parameters",
                                          "TOFCaloDefaultContext");
    t->addContext("TOFCaloNonDefaultContext");

    containers->Add(t);

    //    p->print();
}

FairParSet* BmnTOFCaloContFact::createContainer(FairContainer* c) {
  /** Calls the constructor of the corresponding parameter container.
   * For an actual context, which is not an empty string and not the default context
   * of this container, the name is concatinated with the context. */
  const char* name=c->GetName();
  FairParSet* t=NULL;
  if (strcmp(name,"BmnTOFCaloGeoPar")==0) {
    t=new BmnTOFCaloGeoPar(c->getConcatName().Data(),c->GetTitle(),c->getContext());
  }
  return t;
}
