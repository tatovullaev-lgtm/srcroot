R__ADD_INCLUDE_PATH($VMCWORKDIR)
#include "macro/run/geometry_run/geometry_hypernis_setup_67_v1.C"

#define ASCII    
#define GEANT4   

#include "FairGenerator.h"
#include "FairPrimaryGenerator.h"
#include "FairMCEventHeader.h"
#include "BmnNewFieldMap.h"
#include <fstream>
#include <iostream>

class WeightedAsciiGenerator : public FairGenerator {
private:
    std::ifstream fFile;
public:
    WeightedAsciiGenerator(const char* fileName) {
        fFile.open(fileName);
        if (!fFile.is_open()) {
            std::cerr << "[ERROR] Не удалось открыть входной файл с весами: " << fileName << std::endl;
        }
    }
    ~WeightedAsciiGenerator() {
        if (fFile.is_open()) fFile.close();
    }
    Bool_t ReadEvent(FairPrimaryGenerator* primGen) override {
        if (!fFile.is_open()) return kFALSE;

        Int_t nTracks = 0, eventID = 0;
        Double_t vx = 0., vy = 0., vz = 0., weight = 1.0;

        // Читаем 6 чисел из заголовка события (nTracks, eventID, vx, vy, vz, weight)
        if (!(fFile >> nTracks >> eventID >> vx >> vy >> vz >> weight)) {
            return kFALSE; // Конец файла
        }

        // Записываем вес в поле прицельного параметра (fB) заголовка события
        FairMCEventHeader* header = primGen->GetEvent();
        if (header) {
            header->SetEventID(eventID);
            header->SetVertex(vx, vy, vz);
            header->SetB(weight);
        }

        // Считываем частицы события
        for (Int_t i = 0; i < nTracks; i++) {
            Int_t pdg = 0;
            Double_t px = 0., py = 0., pz = 0.;
            fFile >> pdg >> px >> py >> pz;
            primGen->AddTrack(pdg, px, py, pz, vx, vy, vz);
        }
        return kTRUE;
    }
};

// void run_sim_HyperNIS_DK_1(TString inFile = "", TString outFile = "Li_3_3GeV5000000_HyperNIS.root", Int_t nStartEvent = 0, Int_t nEvents = 1000, Bool_t useRealEffects = kFALSE) {
//void run_sim_HyperNIS_DK_1(TString inFile = "", TString outFile = "/scratch3/naryshk/Li_3_3GeV5000000_HyperNIS_20k_v1.root", Int_t nStartEvent = 0, Int_t nEvents = 2000, Bool_t useRealEffects = kFALSE) {

void run_sim_HyperNIS_DK_1(
    TString inFile = "/scratch3/naryshk/dp2pn_BMN_input_weights.txt", // <-- Укажите файл здесь
    TString outFile = "/scratch3/naryshk/Li_3_3GeV5000000_HyperNIS_20k_v3.root", 
    Int_t nStartEvent = 0, 
    Int_t nEvents = 200000
) {


    TStopwatch timer;
    timer.Start();
//    gDebug = 1;
    gDebug = 0;

//    Int_t iVerbose = 2;
    Int_t iVerbose = 1;

    // -----   Create simulation run   ----------------------------------------
    FairRunSim* fRun = new FairRunSim();

    // Choose the Geant Navigation System
#ifdef GEANT3
    fRun->SetName("TGeant3");
#else
    fRun->SetName("TGeant4");
#endif

    // Жестко вызываем геометрию установки HyperNIS со встроенным LAND и CSC!
    geometry(fRun); 

    // Create and Set Event Generator
    FairPrimaryGenerator* primGen = new FairPrimaryGenerator();
    fRun->SetGenerator(primGen);

    // ------- ASCII Generator (BM@N Стандарт ввода dp2pn) --------------------
//    FairAsciiGenerator* AsciiGen = new FairAsciiGenerator("/lhep/users/naryshk/SRC_study_all/gen_for_BMNroot/dp2pn_BMN_input.txt");
//    FairAsciiGenerator* AsciiGen = new FairAsciiGenerator("/scratch3/naryshk/dp2pn_BMN_input_weights.txt");
//    primGen->AddGenerator(AsciiGen);

//     WeightedAsciiGenerator* AsciiGen = new WeightedAsciiGenerator("/scratch3/naryshk/dp2pn_BMN_input_weights.txt");
      WeightedAsciiGenerator* AsciiGen = new WeightedAsciiGenerator(inFile.Data());


     primGen->AddGenerator(AsciiGen);

    // -----   Настройка вывода результатов   ---------------------------------
    fRun->SetSink(new FairRootFileSink(outFile.Data()));
    fRun->SetIsMT(false);

    // -----   Create magnetic field   ----------------------------------------
    Double_t fieldScale = -7.05;
    BmnFieldMap* magField = new BmnNewFieldMap("sp40magnet_qi.root");
    magField->SetPosition(0,0,550.);
    magField->SetScale(fieldScale);
    fRun->SetField(magField);

    // СТРОГО ОТКЛЮЧАЕМ ПАССИВНЫЕ ТРАЕКТОРИИ, ЧТОБЫ ИЗБЕЖАТЬ КРАША СТЕКА НА ID 7, 28, 29!
    fRun->SetStoreTraj(kFALSE);
    fRun->SetRadLenRegister(kFALSE); 

    // -----   Инициализация симуляции (ЗДЕСЬ СОЗДАЮТСЯ СИНГЛТОНЫ!) -------------
    fRun->Init();

    // СТРОГО ПОСЛЕ fRun->Init(): Настраиваем фильтр траекторий!
    FairTrajFilter* trajFilter = FairTrajFilter::Instance();
    if (trajFilter) {
        trajFilter->SetStepSizeCut(0.01); 
        trajFilter->SetMomentumCutP(10e-3); 
        trajFilter->SetStorePrimaries(kTRUE);
        trajFilter->SetStoreSecondaries(kFALSE); 
    }

    FairRuntimeDb *rtdb = fRun->GetRuntimeDb();
    BmnFieldPar* fieldPar = (BmnFieldPar*) rtdb->getContainer("BmnFieldPar");
    fieldPar->SetParameters(magField);
    fieldPar->setChanged();
    fieldPar->setInputVersion(fRun->GetRunId(), 1);

    Bool_t kParameterMerged = kTRUE;
    FairParRootFileIo* output = new FairParRootFileIo(kParameterMerged);
    output->open(gFile);
    rtdb->setOutput(output);
    rtdb->saveOutput();
    rtdb->print();

    // Transport nEvents (Запуск Geant4 транспорта на все 1000 событий)
    fRun->Run(nEvents);

    gGeoManager->CheckOverlaps(0.0001);
    gGeoManager->PrintOverlaps();
    gGeoManager->Export("test.gdml");
    fRun->CreateGeometryFile("full_geometry.root");  // save the full setup geometry to the additional file

    timer.Stop();
    cout << "Macro finished successfully." << endl; 
//    system("ln -s /scratch3/naryshk/Li_3_3GeV5000000_HyperNIS_20k_v1.root .");
    gSystem->Exec(Form("ln -s %s .", outFile.Data()));

}
