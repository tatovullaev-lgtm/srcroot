#include "TGeoVolume.h"
#include "TGeoEltu.h"
//#include "FairGeoMedia.h"
//#include "FairGeoMedium.h"
#include <iostream>
#include <cstdio>

// http://bmnshift.jinr.ru/wiki/lib/exe/fetch.php?media=src_bm_n_55session.pdf
//---------------------------
// Geometry of TOFCalo (more detailed)
// Created by A.Driuk andredryuk@gmail.com
// Date: 06.12.2020
//

//Triggers are centred according the beam position?????
const Int_t NStations = 2;
const Double_t Zshift = 0.; 
const Double_t Xshift = 0.;
const Double_t Yshift = 0.; 

const Double_t rad_to_deg = 3.14159/180.; 

const Double_t xShift=10.*cos(30.*rad_to_deg); 
const Double_t zShift=10.*sin(30.*rad_to_deg);	

const Double_t xTOFleft_far = 500.0*sin(30.*rad_to_deg) +70.*cos(30.*rad_to_deg);
const Double_t zTOFleft_far = 500.0*cos(30.*rad_to_deg) -70.*sin(30.*rad_to_deg);

Int_t iStat; //station number


//(X-Y-Z)Positions of stations (sensitive volumes) -----------------------------
const Double_t StationPositions[NStations][3] = {
    {    xTOFleft_far, 0.00, zTOFleft_far }, 
    {-1.*xTOFleft_far, 0.00, zTOFleft_far }, 
//    {310.622, 0.00, 398.013}, 
};

// X-Y Z Sizes of the triggers
const Double_t StationLength[NStations][3] = {
    {200., 10., 6.}, // TOFCalo
    {200., 10., 6.}, // TOFCalo
};

//Angle Rotation of Station along X, Y, Z direction
const Double_t Rotation[NStations][3] = {
    { 90.0,  30.0, 0.0}, //TOFCalo
    { 90.0,  -30.0, 0.0}, //TOFCalo
};

//GeoManager
TGeoManager* gGeoMan = NULL;

//media
TGeoMedium *pMedAir = 0;
TGeoMedium* pMedBC408 = 0;

class FairGeoMedia;
class FairGeoBuilder;

TGeoVolume *CreateStation(TString station_name);


void DefineRequiredMedia(FairGeoMedia* geoMedia, FairGeoBuilder* geoBuild) {

    //air medium
    FairGeoMedium* mAir = geoMedia->getMedium("air");
    if ( ! mAir ) Fatal("Main", "FairMedium air not found");
    geoBuild->createMedium(mAir);
    pMedAir = gGeoManager->GetMedium("air");
    if ( ! pMedAir ) Fatal("Main", "Medium air not found");
  
    FairGeoMedium* mBC408 = geoMedia->getMedium("BC408");
    if ( ! mBC408 ) Fatal("Main", "FairMedium BC408 not found");
    geoBuild->createMedium(mBC408);
    pMedBC408 = gGeoManager->GetMedium("BC408");
    if ( ! pMedBC408 ) Fatal("Main", "Medium BC408 not found");
}

void create_rootgeom_TOFCalo() {
    // ----  set working directory  --------------------------------------------
    TString gPath = gSystem->Getenv("VMCWORKDIR");

    // -------   Geometry file name (output)   ----------------------------------
    const TString geoDetectorName = "TOFCalo";
    const TString geoDetectorVersion = "RunSRC";
    const TString geoFileName = gPath + "/geometry/" + geoDetectorName + "_"+ geoDetectorVersion + ".root";

    // ----  global geometry parameters  ---------------------------------------
    FairGeoLoader*    geoLoad = new FairGeoLoader("TGeo","FairGeoLoader");
    FairGeoInterface* geoFace = geoLoad->getGeoInterface();

    // -------   Load media from media file   ----------------------------------
    TString medFile = gPath + "/geometry/media.geo";
    geoFace->setMediaFile(medFile);
    geoFace->readMedia();
    FairGeoMedia*   geoMedia = geoFace->getMedia();
    FairGeoBuilder* geoBuild = geoLoad->getGeoBuilder();

    DefineRequiredMedia(geoMedia, geoBuild);

    // --------------   Create geometry and top volume  -------------------------
    gGeoMan = (TGeoManager*)gROOT->FindObject("FAIRGeom");
    gGeoMan->SetName(geoDetectorName + "_geom");
    TGeoVolume* top = new TGeoVolumeAssembly("TOP");
    top->SetMedium(pMedAir);
    gGeoMan->SetTopVolume(top);

// std::cout << xTOFleft_far << "   " <<   zTOFleft_far << std::endl;
// printf("%f   %f\n", xTOFleft_far, zTOFleft_far);


    // Define TOP Geometry
    TGeoVolume* TOFCalo = new TGeoVolumeAssembly(geoDetectorName);
    TOFCalo->SetMedium(pMedAir);
    TOFCalo->SetTransparency(50);

    if(1) {
        iStat = 0; //station number

//        TGeoTranslation *TOFCaloPos_trans0 = new TGeoTranslation("TOFCaloPos_trans0", 
//            StationPositions[iStat][0], StationPositions[iStat][1], StationPositions[iStat][2]);	

     for(Int_t ish0 =0; ish0<15; ish0++) {
        TGeoTranslation *TOFCaloPos_trans0 = new TGeoTranslation("TOFCaloPos_trans0", 
            StationPositions[iStat][0]-xShift*float(ish0), StationPositions[iStat][1], 
            StationPositions[iStat][2]+zShift*float(ish0));

        TGeoBBox *bodyTOFCalo0 = new TGeoBBox("bodyTOFCalo0", StationLength[iStat][0]/2.,  StationLength[iStat][1]/2., StationLength[iStat][2]/2.);	
        TGeoVolume *TOFCaloActiveVolumeV10 = new TGeoVolume("TOFCalo2ActiveVolumeV10", bodyTOFCalo0);
        TOFCaloActiveVolumeV10->SetMedium(pMedBC408);
        TOFCaloActiveVolumeV10->SetLineColor(kGray);
        TGeoRotation* DetPos_rotTOFCalo0 = new TGeoRotation("DetPos_rotTOFCalo0", Rotation[iStat][0], Rotation[iStat][1], Rotation[iStat][2]);
        TOFCalo->AddNode(TOFCaloActiveVolumeV10, ish0, new TGeoCombiTrans(*TOFCaloPos_trans0, *DetPos_rotTOFCalo0));
                                         }

        iStat = 1; //station number

     for(Int_t ish1 =0; ish1<15; ish1++) {
        TGeoTranslation *TOFCaloPos_trans1 = new TGeoTranslation("TOFCaloPos_trans1", 
            StationPositions[iStat][0]+xShift*float(ish1), StationPositions[iStat][1], 
            StationPositions[iStat][2]+zShift*float(ish1));

        TGeoBBox *bodyTOFCalo1 = new TGeoBBox("bodyTOFCalo1", StationLength[iStat][0]/2.,  StationLength[iStat][1]/2., StationLength[iStat][2]/2.);	
        TGeoVolume *TOFCaloActiveVolumeV11 = new TGeoVolume("TOFCalo2ActiveVolumeV11", bodyTOFCalo1);
        TOFCaloActiveVolumeV11->SetMedium(pMedBC408);
        TOFCaloActiveVolumeV11->SetLineColor(kGray);
        TGeoRotation* DetPos_rotTOFCalo1 = new TGeoRotation("DetPos_rotTOFCalo1", Rotation[iStat][0], Rotation[iStat][1], Rotation[iStat][2]);
        TOFCalo->AddNode(TOFCaloActiveVolumeV11, ish1, new TGeoCombiTrans(*TOFCaloPos_trans1, *DetPos_rotTOFCalo1));
                                         }
           }
 

   


    top->AddNode(TOFCalo, 0);
    top->SetVisContainers(kTRUE);

    // ---------------   Finish   -----------------------------------------------
    gGeoMan->CloseGeometry();
    gGeoMan->CheckOverlaps(0.0001);
    gGeoMan->PrintOverlaps();
    gGeoMan->Test();
    //gGeoMan->RestoreMasterVolume();

    TFile* geoFile = new TFile(geoFileName, "RECREATE");
    top->Write();
    geoFile->Close();
//    top->Draw("ogl");
    top->Draw();
}
