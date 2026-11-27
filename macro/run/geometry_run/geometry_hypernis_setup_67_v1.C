// construct detector geometry
#ifndef GEOMETRY_HYPERNIS_GUARD
#define GEOMETRY_HYPERNIS_GUARD

void geometry(FairRunSim *fRun)
{
    // Set Material file Name
    fRun->SetMaterials("media.geo");

    // -----   Create passive volumes   -------------------------
    FairModule* cave = new FairCave("CAVE");
    cave->SetGeometryFileName("cave.geo"); //air
    //cave->SetGeometryFileName("cave_JK.geo"); //JK, vacuum
    fRun->AddModule(cave);

    FairModule* magnet = new FairMagnet("MAGNET");
    //magnet->SetGeometryFileName("magnetSP40_geometry_qi.root");
    //magnet->SetGeometryFileName("magnet_SP40_1_DK_67cm.root");
    magnet->SetGeometryFileName("magnet_SP40_1_DK_67cm_test.root");
    fRun->AddModule(magnet);

/*
    FairModule* magnet = new FairMagnet("magnetSP57");
//    FairModule* target = new FairTarget("Target");
//    target->SetGeometryFileName("target_CsI.geo");
    magnet->SetGeometryFileName("magnetSP57_1.root");
    fRun->AddModule(magnet);
*/

    FairModule* target = new FairMagnet("magnetSP57");
//    FairModule* target = new FairTarget("Target");
//    target->SetGeometryFileName("target_CsI.geo");
    target->SetGeometryFileName("magnetSP57_1.root");
    fRun->AddModule(target);



    
    // -----   Create detectors        -------------------------


    FairDetector* TOFCalo = new BmnTOFCalo("TOFCalo", kTRUE);
    TOFCalo->SetGeometryFileName("TOFCalo_RunSRC.root");
    fRun->AddModule(TOFCalo);



// ------   LAND (R3B Large Area Neutron Detector)   -------------------------
//    FairDetector* LAND = new R3BLand("R3BLand", kTRUE); // Конструктор BM@N работает идеально!
//    LAND->SetGeometryFileName("land_v1.geo.root");
//    fRun->AddModule(LAND);

// ------   LAND (R3B Large Area Neutron Detector)   -------------------------
    FairDetector* LAND = new R3BLand("R3BLand", kTRUE);
    LAND->SetGeometryFileName("land_v1.geo.root"); // СТРОГО ОБЯЗАТЕЛЬНО!
    fRun->AddModule(LAND);
// ---------------------------------------------------------------------------

// New Neutron Det
//YN    FairDetector* NDET_common = new BmnBC("NDET_common", kTRUE);
//    NDET_common->SetGeometryFileName("Ndet_geo_period8.root");
//YN    NDET_common->SetGeometryFileName("LANDProto.root");
//YN    fRun->AddModule(NDET_common);


//YN
    FairDetector* csc = new BmnCSC("CSC", kTRUE);

//    csc->SetGeometryFileName("FullCSC_Run8_detailed.root");
//YN 27022026    csc->SetGeometryFileName("CSC_RunSRCSpring2018.root"); // OK with CSC points
//wrk report    csc->SetGeometryFileName("CSC_for_SRC_PNPI.root"); // OK with CSC points

    csc->SetGeometryFileName("CSC_for_SRC_PNPI_2arms.root"); // OK with CSC points

//wrc    csc->SetGeometryFileName("CSC_Yaopeng.root"); // no CSC points
//    csc->SetGeometryFileName("create_rootgeom_CSC_RunSRCSpring2018.root");
//    csc->SetGeometryFileName("create_rootgeom_FullCSC_Run8_detailed.root");
    fRun->AddModule(csc);

}
#endif

