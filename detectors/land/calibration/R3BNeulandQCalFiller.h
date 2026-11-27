#ifndef R3BNEULANDQCALFILLER_H
#define R3BNEULANDQCALFILLER_H

#include "FairTask.h"

class TClonesArray;
class FairEventHeader;

class R3BNeulandQCalFiller : public FairTask{
    public:
	R3BNeulandQCalFiller();
	~R3BNeulandQCalFiller();
	  
	virtual InitStatus Init();
	virtual void Exec(Option_t* option); 
	  
    private:	
	TClonesArray* data;
        FairEventHeader* Header; 
	Int_t i = 0;
	
    public:
	ClassDef(R3BNeulandQCalFiller,1);
};

#endif
