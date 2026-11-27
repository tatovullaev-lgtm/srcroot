#include <TFile.h>
#include <TTree.h>
#include "TVector3.h"
#include <TBranch.h>
//#include "../../QA/BmnMCTrack.h"
#include "BmnMCTrack.h"
#include "BmnMCPoint.h"
#include "CbmMCTrack.h"  // Also try this
#include "FairRootManager.h"
#include "BmnCSCPoint.h"

void read_mytree() {
   TFile *f = TFile::Open("Li_3_3GeV5000000_HyperNIS.root");
   TTree *tree = (TTree*)f->Get("bmndata");


    TH1F *h_diff = new TH1F("h_diff", ";p_{truth} - p_{after_quad}, GeV/c; N_{events};", 100, 0., 0.01);
    TH1F *h_diff_theta = new TH1F("h_diff_theta", ";#theta_{gen} - #theta_{after quad, deg.}; N_{events}", 100, -1., 1.);
    TH1F *h_theta_CSC  = new TH1F("h_theta_CSC", ";#theta_{after quad, deg.}; N_{events}", 100, 30., 60.);
    TH1F *h_theta_gen  = new TH1F("h_theta_gen", ";#theta_{gen, deg.}; N_{events}", 100, 30., 60.);

    TH1F *h_diff_phi   = new TH1F("h_diff_phi", ";#phi_{gen} - #phi_{after quad, deg.}; N_{events}", 100, -1., 1.);
    TH1F *h_phi_CSC    = new TH1F("h_phi_CSC", ";#phi_{after quad, deg.}; N_{events}", 100, 160.,185.);
    TH1F *h_phi_gen    = new TH1F("h_phi_gen", ";#phi_{gen, deg.}; N_{events}", 100, 160., 185.);

    FairRootManager* ioman = FairRootManager::Instance();
    if (!ioman) { printf("No FairRootManager!\n"); return; }

    TClonesArray* fMCTrack = nullptr;
    tree->SetBranchAddress("MCTrack", &fMCTrack);

    Int_t    fTrackID[100] = {0};  //
    Int_t    fStation[100] = {0};  // 
    Int_t    fModule[100] = {0};  // 
    Double_t fX_out[100] = {0.0};  // 
    Double_t fY_out[100] = {0.0};  // 
    Double_t fZ_out[100] = {0.0};  // 
    Double_t fPx_out[100] = {0.0};  // 
    Double_t fPy_out[100] = {0.0};  // 
    Double_t fPz_out[100] = {0.0};  // 
    Int_t    fPdgId[100] = {0};  // 
    Int_t    fIsPrimary[100] = {0};


    tree->SetBranchAddress("CSCPoint.fTrackID", fTrackID);
    tree->SetBranchAddress("CSCPoint.fStation", fStation);
    tree->SetBranchAddress("CSCPoint.fModule", fModule);

    tree->SetBranchAddress("CSCPoint.fIsPrimary", fIsPrimary);
    tree->SetBranchAddress("CSCPoint.fPdgId", fPdgId);

    tree->SetBranchAddress("CSCPoint.fX_out", fX_out);
    tree->SetBranchAddress("CSCPoint.fY_out", fY_out);
    tree->SetBranchAddress("CSCPoint.fZ_out", fZ_out);

    tree->SetBranchAddress("CSCPoint.fPx_out", fPx_out);
    tree->SetBranchAddress("CSCPoint.fPy_out", fPy_out);
    tree->SetBranchAddress("CSCPoint.fPz_out", fPz_out);


//   TClonesArray *cscPoints = (TClonesArray*)ioman->GetObject("CSCPoint");


   Long64_t nentries = tree->GetEntries();
   for (Long64_t i=0; i<nentries; i++) {
//   for (Long64_t i=0; i<10; i++) {
      tree->GetEntry(i);

     cout << i << endl;

     for (int i1 = 0; i1 < 100; i1++) {
         if (fZ_out[i1] != 0) {
             if (i1 == 0)cout << i << "  " << fStation[i1] << "  " << fIsPrimary[i1] << "  "  << fPdgId[i1] << endl;

      if(fStation[i1]==11&&fModule[i1]==3&&fIsPrimary[i1]==1&&fPdgId[i1]==2212) {
//      if(fStation[i1]==0&&fModule[i1]==3&&fIsPrimary[i1]==1&&fPdgId[i1]==2212) {

           if(fX_out[i1] > -330. && fX_out[i1] < -270.&&fY_out[i1] > -40.&&fY_out[i1] < 40){
//           if(fModule[i1]==3){
            Double_t P_out_CSC = sqrt(fPx_out[i1]*fPx_out[i1]+fPy_out[i1]*fPy_out[i1]+fPz_out[i1]*fPz_out[i1]);

             CbmMCTrack* track = (CbmMCTrack*)fMCTrack->At(fTrackID[i1]);
             Double_t primPx,primPy,primPz;
             Double_t pStartX,pStartY,pStartZ;
             Int_t iniPDG;

                       primPx = track->GetPx(); 
                       primPy = track->GetPy(); 
                       primPz = track->GetPz(); 
                       pStartX =track->GetStartX() ;
                       pStartY =track->GetStartY() ;
                       pStartZ =track->GetStartZ() ;

                       iniPDG = track->GetPdgCode();

            printf("Entry %lld %i: fX_out = %f %f %f %f\n", i, i1, fX_out[i1], fY_out[i1], fZ_out[i1], P_out_CSC);

               std::cout << "OUT_1      " << fPz_out[i1] << " " << primPz << " " << fTrackID[i1] << "  " << fPdgId[i1] << "   " 
               << iniPDG << "  " << fMCTrack->GetEntriesFast() << "  " << pStartX << "  " << pStartY << " " << pStartZ << "  " 
               << endl; 
    
            TVector3 p_gen(primPx, primPy, primPz);
            Double_t theta_genMC = p_gen.Theta();  // Radians, 0 to π
            Double_t phi_genMC = p_gen.Phi();      // Radians, -π to π
            Double_t theta_deg_genMC = theta_genMC * TMath::RadToDeg(); //  Convert to degrees
            Double_t phi_deg_genMC = phi_genMC * TMath::RadToDeg();     //  Convert to degrees

            TVector3     p_after_quad(fPx_out[i1], fPy_out[i1], fPz_out[i1]);
            Double_t theta_after_quad  =  p_after_quad.Theta();  // Radians, 0 to π
            Double_t   phi_after_quad  =  p_after_quad.Phi();      // Radians, -π to π
            Double_t theta_deg_after_quad  =  theta_after_quad * TMath::RadToDeg(); //  Convert to degrees
            Double_t   phi_deg_after_quad  =  phi_after_quad * TMath::RadToDeg();     //  Convert to degrees


            cout << " THETA       = " << theta_deg_genMC << "     " << theta_deg_after_quad << endl;
            cout << "   PHI       = " << phi_deg_genMC   << "     " << phi_deg_after_quad << endl;

            printf("Entry %lld %i: P = %f %f %f %f %f %f \n", i, i1, p_gen.Mag(), p_after_quad.Mag(), 
                          theta_deg_genMC, theta_deg_after_quad, phi_deg_genMC, phi_deg_after_quad);


            h_diff->Fill(p_gen.Mag()-p_after_quad.Mag());
            h_theta_CSC->Fill(theta_deg_after_quad);
            h_theta_gen->Fill(theta_deg_genMC);
            h_diff_theta->Fill(theta_deg_genMC-theta_deg_after_quad);

            h_phi_CSC->Fill(phi_deg_after_quad);
            h_phi_gen->Fill(phi_deg_genMC);
            h_diff_phi->Fill(phi_deg_genMC-phi_deg_after_quad);
                                                                  }
         }

    }

     fZ_out[i1]=0;

}



   }

  TFile *file = new TFile("hist_dp.root", "RECREATE");
  h_diff->Write();
  h_theta_CSC->Write();
  h_theta_gen->Write();
  h_diff_theta->Write();

  h_phi_CSC->Write();
  h_phi_gen->Write();
  h_diff_phi->Write();

  file->Close();

}
