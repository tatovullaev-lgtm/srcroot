/*
 * Baranov D., modified by Yu. Naryshkin
 * 17.05.2019
 * Use this macro to create ROOT geometry for the RunSRCSpring2018 CSC (Cathode
 * Strip Chamber)
 * configuration (BM@N SRC RUN-7)
 *
 * WARNING: all units is in cm!!!
 *
 */

#include "TString.h"
#include "TGeoVolume.h"
#include "TGeoMatrix.h"
#include <string>
#include <cmath>


double degToRad(double degrees) {
    return degrees * (M_PI / 180.0);
}

//Set Parameters of CSC --------------------------------------------------------
const Int_t NStations = 4;      //stations in the detector
const Int_t NMaxModules = 1;    //max. number of modules in a station

//(X-Y-Z)Positions of stations

const Double_t First_CSC_dist = 127.656; // cm, Station numbers 0,2  distance to the first chambers (closest to the target)
const Double_t Second_CSC_dist = 313.828; // cm, Station numbers 1,3 distance to the sewcond chambers (far from the target)

const Double_t XStationPositions[NStations] = { First_CSC_dist * sin(degToRad(30.)), Second_CSC_dist * sin(degToRad(30.)), First_CSC_dist * sin(degToRad(-30.)), Second_CSC_dist * sin(degToRad(-30.)) }; //geometry center  (original)
const Double_t YStationPositions[NStations] = { 0., 0., 0., 0. }; //geometry center (original)
const Double_t ZStationPositions[NStations] = { First_CSC_dist * cos(degToRad(30.)), Second_CSC_dist * cos(degToRad(30.)), First_CSC_dist * cos(degToRad(-30.)), Second_CSC_dist * cos(degToRad(-30.))}; //outer side nearest to the target (original)

//wrk const Double_t XStationPositions[NStations] = { 63.8281, 156.914, -63.8281, -156.914 }; //geometry center  (original)
//wrk const Double_t YStationPositions[NStations] = { 0., 0., 0., 0. }; //geometry center (original)
//wrk const Double_t ZStationPositions[NStations] = { 110.554 , 271.783, 110.554, 271.783}; //outer side nearest to the target (original)

//Sizes of elements (cm) -------------------------------------------------------

//Gas volume sizes (module: half of station)
const Double_t XGasSize[NStations] = {50., 100., 50., 100.};
const Double_t YGasSize[NStations] = {50., 100., 50., 100.};
const Double_t ZGasSize[NStations] = {0.44, 0.44, 0.44, 0.44};

//Sensitive volume sizes (module: half of station)
const Double_t XSensSize[NStations] = {50., 100., 50., 100.};
const Double_t YSensSize[NStations] = {50., 100., 50., 100.}; 
const Double_t ZSensSize[NStations] = {0.075, 0.075, 0.075, 0.075};

//Sensitive volume Cu cover sizes (module: half of station)
const Double_t XCuSize[NStations] = {50., 100., 50., 100.};
const Double_t YCuSize[NStations] = {50., 100., 50., 100.}; 
const Double_t ZCuSize[NStations] = {0.0018, 0.0018, 0.0018, 0.0018};

//Sensitive volume HoneyComb 1 sizes (module: center of station)
const Double_t XHoneyComb1Size[NStations] = {50., 100., 50., 100.};
const Double_t YHoneyComb1Size[NStations] = {50., 100., 50., 100.}; 
const Double_t ZHoneyComb1Size[NStations] = {0.4, 0.4, 0.4, 0.4};

Double_t wireRadius = 0.025;  // 50 мкм диаметр = 0.025 мм радиус
         


//(X-Y-Z)Shifts of modules in each station
const Double_t XModuleShifts[NStations][NMaxModules] = { //centers of gas volume
    {0.0}, {0.0}, {0.0}, {0.0} };
const Double_t YModuleShifts[NStations][NMaxModules] = { //centers of gas volume
    {0.0}, {0.0}, {0.0}, {0.0} };
const Double_t ZModuleShifts[NStations][NMaxModules] = { //distances from st.side to mod.side
    {0.0}, {0.0}, {0.0}, {0.0} };


//------------------------------------------------------------------------------

//GeoManager
TGeoManager* gGeoMan = NULL;

//media
TGeoMedium *pMedAir = 0;
TGeoMedium *pMedCarbon = 0;
TGeoMedium *pMedG10 = 0;
TGeoMedium *pMedFiberGlass = 0;
TGeoMedium *pMedCopper = 0;
TGeoMedium *pMedArCO27030 = 0;
TGeoMedium *pMedArgonIsobutane7525 = 0;
TGeoMedium *pMedRohacell = 0;
TGeoMedium *pHoneycomb = 0;
TGeoMedium *pMedTungsten = 0;

class FairGeoMedia;
class FairGeoBuilder;

TGeoVolume *CreateStation(TString station_name);
TGeoVolume *CreateModule(TString module_name);

void DefineRequiredMedia(FairGeoMedia* geoMedia, FairGeoBuilder* geoBuild) {

    //air medium
    FairGeoMedium* mAir = geoMedia->getMedium("air");
    if ( ! mAir ) Fatal("Main", "FairMedium air not found");
    geoBuild->createMedium(mAir);
    pMedAir = gGeoManager->GetMedium("air");
    if ( ! pMedAir ) Fatal("Main", "Medium air not found");

    //honeycomb medium
    FairGeoMedium* mHoneycomb = geoMedia->getMedium("AramidHoneyComb");
    if ( ! mHoneycomb ) Fatal("Main", "FairMedium AramidHoneyComb not found");
    geoBuild->createMedium(mHoneycomb);
    pHoneycomb = gGeoManager->GetMedium("AramidHoneyComb");
    if ( ! pHoneycomb ) Fatal("Main", "Medium AramidHoneyComb not found");

    //carbon medium
    FairGeoMedium* mCarbon = geoMedia->getMedium("carbon");
    if ( ! mCarbon  ) Fatal("Main", "FairMedium carbon not found");
    geoBuild->createMedium(mCarbon);
    pMedCarbon = gGeoManager->GetMedium("carbon");
    if ( ! pMedCarbon ) Fatal("Main", "Medium carbon not found");

    //G10 medium
    FairGeoMedium* mG10 = geoMedia->getMedium("G10");
    if ( ! mG10  ) Fatal("Main", "FairMedium G10 not found");
    geoBuild->createMedium(mG10);
    pMedG10 = gGeoManager->GetMedium("G10");
    if ( ! pMedG10 ) Fatal("Main", "Medium G10 not found");

    //fiberglass medium
    FairGeoMedium* mFiberGlass = geoMedia->getMedium("fiberglass");
    if ( ! mFiberGlass  ) Fatal("Main", "FairMedium fiberglass not found");
    geoBuild->createMedium(mFiberGlass);
    pMedFiberGlass = gGeoManager->GetMedium("fiberglass");
    if ( ! pMedFiberGlass  ) Fatal("Main", "Medium fiberglass not found");

    //arco27020 medium
    FairGeoMedium* mArCO27030 = geoMedia->getMedium("arco27030");
    if ( ! mArCO27030  ) Fatal("Main", "FairMedium arco27030 not found");
    geoBuild->createMedium(mArCO27030);
    pMedArCO27030= gGeoManager->GetMedium("arco27030");
    if ( ! pMedArCO27030  ) Fatal("Main", "Medium arco27030 not found");

    //ArgonIsobutane (75/25): Ar-iC4H10 medium
    FairGeoMedium* mArgonIsobutane7525 = geoMedia->getMedium("ArgonIsobutane7525");
    if ( ! mArgonIsobutane7525  ) Fatal("Main", "FairMedium ArgonIsobutane7525 not found");
    geoBuild->createMedium(mArgonIsobutane7525);
    pMedArgonIsobutane7525= gGeoManager->GetMedium("ArgonIsobutane7525");
    if ( ! pMedArgonIsobutane7525  ) Fatal("Main", "Medium ArgonIsobutane7525 not found");

    //Rohacell medium
    FairGeoMedium* mRohacell = geoMedia->getMedium("rohacellhf71");
    if ( ! mRohacell  ) Fatal("Main", "FairMedium rohacellhf71 not found");
    geoBuild->createMedium(mRohacell);
    pMedRohacell= gGeoManager->GetMedium("rohacellhf71");
    if ( ! pMedRohacell  ) Fatal("Main", "Medium rohacellhf71 not found");


    //Copper: Cu medium
    FairGeoMedium* mCopper = geoMedia->getMedium("copper");
    if (!mCopper) Fatal("Main", "FairMedium copper not found");
    geoBuild->createMedium(mCopper);
    pMedCopper = gGeoManager->GetMedium("copper");
    if (!pMedCopper)
        Fatal("Main", "Medium copper not found");


    //tungten medium
    FairGeoMedium* mTungsten = geoMedia->getMedium("tungsten");
    if ( ! mTungsten ) Fatal("Main", "FairMedium tungsten not found");
    geoBuild->createMedium(mTungsten);
    pMedTungsten = gGeoManager->GetMedium("tungsten");
    if ( ! pMedTungsten ) Fatal("Main", "Medium tungsten not found");

}

void create_rootgeom_CSC_for_SRC_PNPI_2arms() {

    // ----  set working directory  --------------------------------------------
    TString gPath = gSystem->Getenv("VMCWORKDIR");

    // -------   Geometry file name (output)   ----------------------------------
    const TString geoDetectorName = "CSC";
//    const TString geoDetectorVersion = "RunSRCSpring2018";
    const TString geoDetectorVersion = "for_SRC_PNPI_2arms";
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
    // -------------------------------------------------------------------------

    // --------------   Create geometry and top volume  ------------------------
    gGeoMan = (TGeoManager*)gROOT->FindObject("FAIRGeom");
    gGeoMan->SetName(geoDetectorName + "_geom");
    TGeoVolume* top = new TGeoVolumeAssembly("TOP");
    top->SetMedium(pMedAir);
    gGeoMan->SetTopVolume(top);
    //gGeoMan->SetTopVisible(1);
    // -------------------------------------------------------------------------

    // Define TOP Geometry
    TGeoVolume* CSC = new TGeoVolumeAssembly(geoDetectorName);
    CSC->SetMedium(pMedAir);




    //station 0 (consisting of four modules)
    if(1) {
        Int_t stationNum = 0; //station number

        TGeoVolume *station = CreateStation(TString("station")+TString::Itoa(stationNum, 10));

        TGeoVolume *module0 = CreateModule(TString("module0_")+station->GetName());

        TGeoCombiTrans *module0_transform = new TGeoCombiTrans();
            module0_transform->SetTranslation(XModuleShifts[stationNum][0], YModuleShifts[stationNum][0], ZModuleShifts[stationNum][0]);

        TGeoCombiTrans *station_transform = new TGeoCombiTrans();
        station_transform->RotateY(30);
        station_transform->SetTranslation(XStationPositions[stationNum], YStationPositions[stationNum], ZStationPositions[stationNum]);

        station->AddNode(module0, 0, new TGeoCombiTrans(*module0_transform));

        CSC->AddNode(station, 0, station_transform);
    }




    //station 1 (consisting of four modules)
    if(2) {
        Int_t stationNum = 1; //station number

        TGeoVolume *station1 = CreateStation(TString("station1")+TString::Itoa(stationNum, 10));

        TGeoVolume *module0 = CreateModule(TString("module0_")+station1->GetName());

        TGeoCombiTrans *module0_transform = new TGeoCombiTrans();
            module0_transform->SetTranslation(XModuleShifts[stationNum][0], YModuleShifts[stationNum][0], ZModuleShifts[stationNum][0]);

        TGeoCombiTrans *station_transform1 = new TGeoCombiTrans();
        station_transform1->RotateY(30);
        station_transform1->SetTranslation(XStationPositions[stationNum], YStationPositions[stationNum], ZStationPositions[stationNum]);

        station1->AddNode(module0, 0, new TGeoCombiTrans(*module0_transform));

        CSC->AddNode(station1, 0, station_transform1);
    }


    //station 2 (consisting of four modules)
    if(3) {
        Int_t stationNum = 2; //station number

        TGeoVolume *station2 = CreateStation(TString("station2")+TString::Itoa(stationNum, 10));

        TGeoVolume *module0 = CreateModule(TString("module0_")+station2->GetName());

        TGeoCombiTrans *module0_transform = new TGeoCombiTrans();
            module0_transform->SetTranslation(XModuleShifts[stationNum][0], YModuleShifts[stationNum][0], ZModuleShifts[stationNum][0]);

        TGeoCombiTrans *station_transform2 = new TGeoCombiTrans();
        station_transform2->RotateY(-30);
        station_transform2->SetTranslation(XStationPositions[stationNum], YStationPositions[stationNum], ZStationPositions[stationNum]);

        station2->AddNode(module0, 0, new TGeoCombiTrans(*module0_transform));

        CSC->AddNode(station2, 0, station_transform2);
    }


    //station 3 (consisting of four modules)
    if(4) {
        Int_t stationNum = 3; //station number

        TGeoVolume *station3 = CreateStation(TString("station3")+TString::Itoa(stationNum, 10));

        TGeoVolume *module0 = CreateModule(TString("module0_")+station3->GetName());

        TGeoCombiTrans *module0_transform = new TGeoCombiTrans();
            module0_transform->SetTranslation(XModuleShifts[stationNum][0], YModuleShifts[stationNum][0], ZModuleShifts[stationNum][0]);

        TGeoCombiTrans *station_transform3 = new TGeoCombiTrans();
        station_transform3->RotateY(-30);
        station_transform3->SetTranslation(XStationPositions[stationNum], YStationPositions[stationNum], ZStationPositions[stationNum]);

        station3->AddNode(module0, 0, new TGeoCombiTrans(*module0_transform));

        CSC->AddNode(station3, 0, station_transform3);
    }


    top->AddNode(CSC, 0);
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
    top->Draw("");
}

TGeoVolume *CreateStation(TString station_name) {

    TGeoVolume *stationA = new TGeoVolumeAssembly(station_name);
    stationA->SetMedium(pMedAir);

    return stationA;
}

TGeoVolume *CreateModule(TString module_name) {

     Double_t x_area_size;
     Double_t y_area_size;
     Double_t nW_max;

    if(module_name.Contains("station0") || module_name.Contains("station2") ) { 
     x_area_size = 50.;
     y_area_size = 50.;
     nW_max = 250;
                                                                              }
    if(module_name.Contains("station1") || module_name.Contains("station3") ) { 
     x_area_size = 100.;
     y_area_size = 100.;
     nW_max = 500;
                                                                              }

    Double_t module_x_size = x_area_size;
    Double_t module_y_size = y_area_size;
    Double_t module_z_size = 5.;

    Double_t honeycomb_x_size = x_area_size;
    Double_t honeycomb_y_size = y_area_size;
    Double_t honeycomb_z_size = 0.4;

    Double_t Cufoil_x_size = x_area_size;
    Double_t Cufoil_y_size = y_area_size;
    Double_t Cufoil_z_size = 0.0018;

    Double_t Strip_Cu_x_size = x_area_size;
    Double_t Strip_Cu_y_size = y_area_size;
    Double_t Strip_Cu_z_size = 0.0018;

    Double_t G10_x_size = x_area_size;
    Double_t G10_y_size = y_area_size;
    Double_t G10_z_size = 0.075;

    Double_t GasVol_x_size = x_area_size;
    Double_t GasVol_y_size = y_area_size;
    Double_t GasVol_z_size = 0.48;

    Double_t G10_cover_x_size = x_area_size;
    Double_t G10_cover_y_size = y_area_size;
    Double_t G10_cover_z_size = 0.02;

    Double_t wireLenght = x_area_size;  // длина проволоки в см

//str.find(substr) != std::string::npos

//    cout << " Module NAME"  << module_name << endl;

    //shapes
    TGeoShape *moduleS = new TGeoBBox("moduleS", module_x_size*0.5, module_y_size*0.5, module_z_size*0.5);
    TGeoShape *honeycombS = new TGeoBBox("honeycombS", honeycomb_x_size*0.5, honeycomb_y_size*0.5, honeycomb_z_size*0.5);
    TGeoShape *CuS = new TGeoBBox("CuS", Cufoil_x_size*0.5, Cufoil_y_size*0.5, Cufoil_z_size*0.5);
    TGeoShape *StripCuS = new TGeoBBox("StripCuS", Strip_Cu_x_size*0.5, Strip_Cu_y_size*0.5, Strip_Cu_z_size*0.5);
    TGeoShape *G10S = new TGeoBBox("G10S", G10_z_size*0.5, G10_z_size*0.5, G10_z_size*0.5);
    TGeoShape *gasS = new TGeoBBox("gasS", GasVol_x_size*.5, GasVol_y_size*0.5, GasVol_z_size*0.5);
    TGeoShape *G10_coverS = new TGeoBBox("G10_coverS", G10_cover_x_size*0.5, G10_cover_y_size*0.5, G10_cover_z_size*0.5);
    TGeoShape *AnodWireS = new TGeoTube("AnodWireS", 0.0, wireRadius, wireLenght*0.5 );
                                                                      
    //volumes
    TGeoVolume *moduleV = new TGeoVolume(TString("moduleV_") + module_name, moduleS);
    TGeoVolume *honeycombV = new TGeoVolume(TString("honeycombV_") + module_name, honeycombS);
    TGeoVolume *CuV = new TGeoVolume(TString("CSCCu_") + module_name, CuS);
    TGeoVolume *StripCuV = new TGeoVolume(TString("CSCStripCu_") + module_name, StripCuS);
    TGeoVolume *G10V = new TGeoVolume(TString("CSCG10_") + module_name, G10S);
    TGeoVolume *gasV = new TGeoVolume(TString("gasV_") + module_name, gasS);
    TGeoVolume *G10_coverV = new TGeoVolume(TString("G10_coverV_") + module_name, G10_coverS);
    TGeoVolume *AnodWireV = new TGeoVolume(TString("AnodWire_") + module_name, AnodWireS);


    //medium

    if(pHoneycomb) { 
        honeycombV->SetMedium(pHoneycomb);
    }
    else Fatal("Main", "Invalid medium for module volume honeycombV!");


    if(pMedAir) moduleV->SetMedium(pMedAir);
    else Fatal("Main", "Invalid medium for module volume moduleV!");

    if(pMedArgonIsobutane7525) {
        gasV->SetMedium(pMedArgonIsobutane7525);
    }
    else Fatal("Main", "Invalid medium for module volumes gasV!");

    if(pMedG10) {
        G10V->SetMedium(pMedG10);
        G10_coverV->SetMedium(pMedG10); 
    }
    else Fatal("Main", "Invalid medium for module volumes G10V, G10_coverV!");

    if(pMedCopper) {
        CuV->SetMedium(pMedCopper);
        StripCuV->SetMedium(pMedCopper);
    }
    else Fatal("Main", "Invalid medium for module volumes StripCuV!");

    if(pMedTungsten) {
        AnodWireV->SetMedium(pMedTungsten);
    }
    else Fatal("Main", "Invalid medium for module volumes AnodWireV!");



//visual parameters

    moduleV->SetLineColor(TColor::GetColor("#cccccc"));
    moduleV->SetTransparency(20);

    gasV->SetLineColor(TColor::GetColor("#47ffca"));
    gasV->SetTransparency(20);

    G10V->SetLineColor(TColor::GetColor("#ff47ca"));
    G10V->SetTransparency(20);

    CuV->SetLineColor(TColor::GetColor("#b87200"));
    CuV->SetTransparency(20);

    StripCuV->SetLineColor(TColor::GetColor("#b87200"));
    StripCuV->SetTransparency(20);

    StripCuV->SetLineColor(TColor::GetColor("#b87200"));
    StripCuV->SetTransparency(20);

    honeycombV->SetLineColor(TColor::GetColor("#00ff55"));
    honeycombV->SetTransparency(20);


    Double_t z_vol_Shift = 0;

// center

    moduleV->AddNode(honeycombV, 0, new TGeoTranslation(0.0, 0.0, 0.0));

    z_vol_Shift = honeycomb_z_size/2.+Cufoil_z_size/2.;
    moduleV->AddNode(CuV, 4, new TGeoTranslation(0., 0., z_vol_Shift ));
    moduleV->AddNode(CuV, 1, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + Cufoil_z_size/2. + G10_z_size/2.;
    moduleV->AddNode(G10V, 2, new TGeoTranslation(0.,  0., z_vol_Shift));
    moduleV->AddNode(G10V, 0, new TGeoTranslation(0.,  0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + G10_z_size/2. + Strip_Cu_z_size/2.;
    moduleV->AddNode(StripCuV, 5, new TGeoTranslation(0., 0., z_vol_Shift ));
    moduleV->AddNode(StripCuV, 0, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + Strip_Cu_z_size/2. + GasVol_z_size/2.;
    moduleV->AddNode(gasV, 1, new TGeoTranslation(0.0, 0.0, z_vol_Shift));
    moduleV->AddNode(gasV, 0, new TGeoTranslation(0.0, 0.0, -1.*z_vol_Shift));

    TGeoRotation *rotW = new TGeoRotation("",0.,90.,0.);
 
    for (Int_t nW = 1; nW < nW_max; nW++) {
     Double_t xWpos = (x_area_size/2. - fabs(nW)*0.2);
    
     // rotation + shift
     gasV->AddNode(AnodWireV, nW, new TGeoCombiTrans(xWpos, 0.0, 0.0, rotW));
     }

    z_vol_Shift = z_vol_Shift + GasVol_z_size/2. + Cufoil_z_size/2.;
    moduleV->AddNode(CuV, 6, new TGeoTranslation(0., 0., z_vol_Shift));
    moduleV->AddNode(CuV, 3, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + Cufoil_z_size/2. + G10_z_size/2.;
    moduleV->AddNode(G10V, 3, new TGeoTranslation(0.,  0., z_vol_Shift));
    moduleV->AddNode(G10V,   1, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + G10_z_size/2. + Cufoil_z_size/2.;
    moduleV->AddNode(CuV, 7, new TGeoTranslation(0., 0., z_vol_Shift));
    moduleV->AddNode(CuV, 2, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + Cufoil_z_size/2. + honeycomb_z_size/2.;
    moduleV->AddNode(honeycombV, 2, new TGeoTranslation(0., 0., z_vol_Shift));
    moduleV->AddNode(honeycombV, 1, new TGeoTranslation(0., 0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + honeycomb_z_size/2. + G10_cover_z_size/2.;
    moduleV->AddNode(G10_coverV, 5, new TGeoTranslation(0.,  0., z_vol_Shift));
    moduleV->AddNode(G10_coverV, 4, new TGeoTranslation(0.,  0., -1.*z_vol_Shift));

    z_vol_Shift = z_vol_Shift + G10_cover_z_size/2. + Cufoil_z_size/2.;
    moduleV->AddNode(CuV, 9, new TGeoTranslation(0., 0., z_vol_Shift));
    moduleV->AddNode(CuV, 8, new TGeoTranslation(0., 0., -1.*z_vol_Shift));


    return moduleV;
}
