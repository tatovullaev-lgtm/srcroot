#include "TSystem.h"
#include <iomanip>
#include <iostream>
#include "TGeoManager.h"
#include "TGeoVolume.h"
#include "TGeoBBox.h"
#include "TGeoCompositeShape.h"
#include "TGeoTube.h"
#include "TGeoMatrix.h"
#include "TMath.h"
#include "TFile.h"
#include "FairGeoLoader.h"
#include "FairGeoInterface.h"
#include "FairGeoMedia.h"
#include "FairGeoBuilder.h"

using namespace std;

// Create Matrix Unity
TGeoRotation *fGlobalRot = new TGeoRotation();

// Create a null translation
TGeoTranslation *fGlobalTrans = new TGeoTranslation();
TGeoRotation *fRefRot = NULL;

Double_t fThetaX = 0.;
Double_t fThetaY = 0.;
Double_t fThetaZ = 0.;
Double_t fPhi   = 0.;
Double_t fTheta = 0.;
Double_t fPsi   = 0.;
Double_t fX = 0.;
Double_t fY = 0.;
Double_t fZ = 1050.;
Bool_t fLocalTrans = kFALSE;
Bool_t fLabTrans = kFALSE;

void create_land_geo(const char* geoTag)
{
  gSystem->Load("libBase.so");
  gSystem->Load("libGeoBase.so");

  fGlobalTrans->SetTranslation(0.0,0.0,0.0);

  Double_t padle_h_dim1x = 100.0;
  Double_t padle_h_dim1y = 5.1;
  Double_t padle_h_dim1z = 5.1;
  Double_t padle_h_dim2x = 100.0;
  Double_t padle_h_dim2y = 5.0;
  Double_t padle_h_dim2z = 5.0;

  // -------   Load media from media file   -----------------------------------
  FairGeoLoader*    geoLoad = new FairGeoLoader("TGeo","FairGeoLoader");
  FairGeoInterface* geoFace = geoLoad->getGeoInterface();
  TString geoPath = gSystem->Getenv("VMCWORKDIR");
  TString medFile = geoPath + "/geometry/media_r3b.geo";
  geoFace->setMediaFile(medFile);
  geoFace->readMedia();
  
  // Сохраняем оригинальный глобальный менеджер симуляции HyperNIS
  TGeoManager* oldGeoManager = gGeoManager;

  // Создаем изолированный локальный менеджер для LAND
  TGeoManager* landGeom = new TGeoManager("LANDgeom", "Локальный менеджер LAND");
  gGeoManager = landGeom; // Временно переключаем глобальный указатель ROOT на LAND
  // --------------------------------------------------------------------------

  // -------   Geometry file name (output)   ----------------------------------
  TString geoFileName = geoPath + "/geometry/land_";
  geoFileName = geoFileName + geoTag + ".geo.root";
  // --------------------------------------------------------------------------

  // -----------------   Get and create the required media    -----------------
  FairGeoMedia*   geoMedia = geoFace->getMedia();
  FairGeoBuilder* geoBuild = geoLoad->getGeoBuilder();

  FairGeoMedium* mBC408 = geoMedia->getMedium("BC408");
  if ( ! mBC408 ) Fatal("Main", "FairMedium BC408 not found");
  geoBuild->createMedium(mBC408);
  TGeoMedium* BC408 = landGeom->GetMedium("BC408");
  if ( ! BC408 ) Fatal("Main", "Medium BC408 not found");

  FairGeoMedium* mIron = geoMedia->getMedium("iron");
  if ( ! mIron ) Fatal("Main", "FairMedium iron not found");
  geoBuild->createMedium(mIron);
  TGeoMedium* Iron = landGeom->GetMedium("iron");
  if ( ! Iron ) Fatal("Main", "Medium iron not found");
  // --------------------------------------------------------------------------

  // --------------   Create geometry and top volume  -------------------------
  TGeoVolume* top = new TGeoVolumeAssembly("LAND");
  landGeom->SetTopVolume(top);
  // --------------------------------------------------------------------------

  Double_t dx1, dx2, dy1, dy2, dz;
  Double_t tx,ty,tz;

  // SHAPES, VOLUMES AND GEOMETRICAL HIERARCHY
  //------------------ Iron shell ------------------------------------------
  TGeoShape* padle_h_box1 = new TGeoBBox("padle_h_box1", padle_h_dim1x, padle_h_dim1y, padle_h_dim1z);
  TGeoShape* padle_h_box2 = new TGeoBBox("padle_h_box2", padle_h_dim2x, padle_h_dim2y, padle_h_dim2z);

  TGeoCompositeShape *sheetbox = new TGeoCompositeShape("diffbox", "padle_h_box1 - padle_h_box2");

  //------------------ Iron endpoints --------------------------------------
  TGeoVolume *bvol = new TGeoVolume("sheetbox", sheetbox, Iron);
  dx1 = 5.10; dx2 = 2.51; dy1 = 5.10; dy2 = 2.51; dz = 5.00;
  TGeoVolume *trap = landGeom->MakeTrd2("atrap", BC408, dx1, dx2, dy1, dy2, dz);
 
  //------------------ Iron sheets -----------------------------------------
  Double_t padle_h_dim3x = 100.0; Double_t padle_h_dim3y = 5.0; Double_t padle_h_dim3z = 0.125;
  TGeoVolume *padle_h_box3 = landGeom->MakeBox("padle_h_box3", BC408, padle_h_dim3x, padle_h_dim3y, padle_h_dim3z);

  Double_t padle_h_dim4x = 100.0; Double_t padle_h_dim4y = 5.0; Double_t padle_h_dim4z = 0.25;
  TGeoVolume *padle_h_box4 = landGeom->MakeBox("padle_h_box4", BC408, padle_h_dim4x, padle_h_dim4y, padle_h_dim4z);

  //------------------ BC408 sheets -----------------------------------------
  Double_t padle_h_dim5x = 100.0; Double_t padle_h_dim5y = 5.0; Double_t padle_h_dim5z = 0.25;
  TGeoVolume *padle_h_box5 = landGeom->MakeBox("padle_h_box5", BC408, padle_h_dim5x, padle_h_dim5y, padle_h_dim5z);

  //------------------ Paddle shell assembly --------------------------------
  TGeoVolume *aLand = new TGeoVolumeAssembly("ALAND");
  TGeoRotation *zeroRotation = new TGeoRotation();
  Double_t xx = 0.; Double_t yy = 0.; Double_t zz = 0.;
  aLand->AddNode(bvol, 1, new TGeoCombiTrans(xx, yy, zz, zeroRotation));

  TGeoRotation *rot1 = new TGeoRotation(); rot1->RotateY(90.);
  xx = 105.; yy = 0.; zz = 0.;
  aLand->AddNode(trap, 2, new TGeoCombiTrans(xx, yy, zz, rot1));

  TGeoRotation *rot2 = new TGeoRotation(); rot2->RotateY(270.);
  xx = -105.; yy = 0.; zz = 0.;
  aLand->AddNode(trap, 3, new TGeoCombiTrans(xx, yy, zz, rot2));

  //------------------ Paddle assembly -------------------------------------
  xx = 0.; yy = 0.; zz = -4.875;
  aLand->AddNode(padle_h_box3, 1, new TGeoCombiTrans(xx, yy, zz, zeroRotation));
  zz = 4.875;
  aLand->AddNode(padle_h_box3, 2, new TGeoCombiTrans(xx, yy, zz, zeroRotation));

  xx = 0.; yy = 0.; zz = -4.;
  for (int i = 1; i < 10; i++) {
    aLand->AddNode(padle_h_box4, i, new TGeoCombiTrans(xx, yy, zz, zeroRotation));
    zz += 1;
  }

  xx = 0.; yy = 0.; zz = -4.5;
  for (int i = 1; i < 11; i++) {
    aLand->AddNode(padle_h_box5, i, new TGeoCombiTrans(xx, yy, zz, zeroRotation));
    zz += 1;
  }

  //----------------------- Assembly ------------------------
  TGeoVolume *cell = new TGeoVolumeAssembly("CELL");
  TGeoRotation *rot4 = new TGeoRotation(); rot4->RotateZ(90.);

  tx = 0.0;
  int nrPaddle = 0, nrPlane = 0;
  double spacing = 0.2;
  double startZ = -(10.2 * 10 + 9 * spacing - 10.2) / 2;
  double startY = -(10.2 * 20 + 19 * spacing - 10.2) / 2;

  for (tz = startZ; nrPlane < 10; tz += 10.2 + spacing) {
    nrPlane++;
    int j = 0;
    for (ty = startY; j < 20; ty += 10.2 + spacing) {
      j++; nrPaddle++;
      if (nrPlane % 2 == 1)
        cell->AddNode(aLand, nrPaddle, new TGeoCombiTrans(tx, ty, tz, zeroRotation));
      else
        cell->AddNode(aLand, nrPaddle, new TGeoCombiTrans(ty, tx, tz, rot4));
    }
  }

  tx = 0.0; ty = 0.0; tz = fZ;
  TGeoCombiTrans *t0 = new TGeoCombiTrans(tx, ty, tz, zeroRotation);
  top->AddNode(cell, 1, t0);

  // ---------------   Finish   -----------------------------------------------
  landGeom->CloseGeometry();
  landGeom->CheckOverlaps(0.001);

  TFile* geoFile = new TFile(geoFileName, "RECREATE");
  top->Write();
  geoFile->Close();
  cout << "=== Чистая геометрия LAND успешно сгенерирована по схеме TOFCalo! ===" << endl;

  // ВОЗВРАЩАЕМ глобальный менеджер HyperNIS на его законное место в памяти ROOT!
  gGeoManager = oldGeoManager; 
}

