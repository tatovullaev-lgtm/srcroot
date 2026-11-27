#include "R3BLand.h"
#include "FairRootManager.h"
#include "FairVolume.h"
#include "TGeoManager.h"
#include "TVirtualMC.h"
#include "TFile.h"        // 
#include "TSystem.h"     // 
#include "TGeoMatrix.h"  // 
#include "TVirtualMCStack.h"
#include <iostream>

using namespace std;

// -----   Конструктор по умолчанию   ------------------------------------------
R3BLand::R3BLand() 
  : FairDetector("R3BLand", kTRUE)
  , fPosIndex(0)                  // Соответствует порядку объявлений в .h
  , fLandCollection(nullptr) 
  , fIsRegistered(kFALSE) // Обнуляем флаг при старте!
{
   fDetId = 33; 
}

// -----   Стандартный нативный конструктор BM@N   -----------------------------
R3BLand::R3BLand(const char* name, Bool_t active)
  : FairDetector(name, active)
  , fPosIndex(0)                  // Соответствует порядку объявлений в .h
  , fLandCollection(new TClonesArray("FairMCPoint"))
  , fIsRegistered(kFALSE) // Обнуляем флаг для BM@N-конструктора!
{
    fDetId = 33;
    // Здесь теперь абсолютно ПУСТО!
}

// -----   Деструктор   --------------------------------------------------------
R3BLand::~R3BLand() {
    if (fLandCollection) {
        fLandCollection->Delete();
        delete fLandCollection;
    }
}

// -----   Инициализация детектора   -------------------------------------------
void R3BLand::Initialize() {
    FairDetector::Initialize(); 
    
    // СТРОГО ОДИН РАЗ: регистрируем ветку только если флаг равен kFALSE!
    if (!fIsRegistered) {
        Register();
        fIsRegistered = kTRUE; // Выставляем в kTRUE, блокируя любые повторные затирания!
    }
}

/*
// -----   Инициализация детектора   -------------------------------------------
void R3BLand::Initialize() {
    FairDetector::Initialize();
    Register();
}
*/
// -----   Регистрация ветки дерева   ------------------------------------------
void R3BLand::Register() {
    if (fLandCollection) {
        FairRootManager::Instance()->Register("R3BLandPoint", "R3BLand", fLandCollection, kTRUE);
        cout << "[INFO LAND] Массив МС-точек R3BLandPoint успешно зарегистрирован в FairRootManager." << endl;
    }
}

// -----   Построение геометрии (Один в один как у BmnTOFCalo)   ----------------
// -----   Построение геометрии (Безопасный ручной импорт без CloseGeometry)   ----------------


// -----   Построение геометрии (Стандарт JINR/BM@N с активацией планок)   -----
void R3BLand::ConstructGeometry() {
    TString fileName = GetGeometryFileName();
    if (fileName.IsNull()) {
        cout << "[ERROR LAND] Имя файла геометрии LAND не задано!" << endl;
        return;
    }

    cout << "[INFO LAND] Нативный автоматический импорт геометрии из файла: " << fileName << endl;
    
    // 1. Вызываем базовый метод FairRoot, который чисто импортирует land_v1.geo.root
    ConstructRootGeometry(); 

    // 2. Извлекаем указатели на объемы из gGeoManager и активируем их трекинг в Geant4
    if (gGeoManager) {
        TGeoVolume* vol_atrap    = gGeoManager->GetVolume("atrap");
        TGeoVolume* vol_pbox3    = gGeoManager->GetVolume("padle_h_box3");
        TGeoVolume* vol_pbox4    = gGeoManager->GetVolume("padle_h_box4");
        TGeoVolume* vol_pbox5    = gGeoManager->GetVolume("padle_h_box5");

        Int_t sensCount = 0;
        if (vol_atrap) { AddSensitiveVolume(vol_atrap); sensCount++; }
        if (vol_pbox3) { AddSensitiveVolume(vol_pbox3); sensCount++; }
        if (vol_pbox4) { AddSensitiveVolume(vol_pbox4); sensCount++; }
        if (vol_pbox5) { AddSensitiveVolume(vol_pbox5); sensCount++; }

        cout << "[INFO LAND] Успешно активировано указателей на объемы: " << sensCount << " из 4." << endl;
    } else {
        cout << "[ERROR LAND] Глобальный gGeoManager не инициализирован!" << endl;
    }
}

// -----   Анализ прохождения частиц (Сбор физических точек)   ------------------


Bool_t R3BLand::ProcessHits(FairVolume* vol) {

    // 1. Фильтр на нулевое энерговыделение
    Double_t edepRaw = TVirtualMC::GetMC()->Edep();
//    if (edepRaw <= 0.0) return kFALSE;

// Вместо проверки edepRaw <= 0.0 проверяем факт входа трека в чувствительный объем:
      if (!TVirtualMC::GetMC()->IsTrackEntering()) {
    return kFALSE;
}


    // 2. Считываем параметры текущего трека Geant4 VMC
    TVirtualMCStack* stack = TVirtualMC::GetMC()->GetStack();
    Int_t curTrackID = stack->GetCurrentTrackNumber();
    Int_t parentID   = stack->GetCurrentParentTrackNumber(); // Объявляем переменную parentID
    Int_t pdgCode    = TVirtualMC::GetMC()->TrackPid(); 

    // ВРЕМЕННЫЙ ФИЛЬТР: записываем ТОЛЬКО первичные нейтроны
    if (pdgCode != 2112 || parentID != -1) {
        return kFALSE; 
    }

// 3. Проверяем, записывали ли мы уже этот нейтрон в текущем событии
    TClonesArray* activeColl = (TClonesArray*)FairRootManager::Instance()->GetObject("R3BLandPoint");
    if (!activeColl) activeColl = fLandCollection;
    if (activeColl) {
        for (Int_t i = 0; i < activeColl->GetEntriesFast(); i++) {
            FairMCPoint* pt = (FairMCPoint*)activeColl->At(i);
            if (pt && pt->GetTrackID() == curTrackID) {
                return kFALSE; // Первая точка входа уже записана, последующие слои игнорируем
            }
        }
    }


    // 3. СКВОЗНОЙ ПЕРЕХВАТ ПАРАМЕТРОВ ШАГА
    // (переменную eLossMeV убрали, так как cout с ней закомментирован и компилятор выдает warning)
    TLorentzVector posIn4, momIn4;
    TVirtualMC::GetMC()->TrackPosition(posIn4);
    TVirtualMC::GetMC()->TrackMomentum(momIn4);
    
/*
Bool_t R3BLand::ProcessHits(FairVolume* vol) {

    // 1. Фильтр на нулевое энерговыделение
    Double_t edepRaw = TVirtualMC::GetMC()->Edep();
//    if (edepRaw <= 0.0) return kFALSE;

    // 2. Считываем параметры текущего трека Geant4 VMC
    Int_t curTrackID = TVirtualMC::GetMC()->GetStack()->GetCurrentTrackNumber();
    Int_t pdgCode    = TVirtualMC::GetMC()->TrackPid(); 

// =========================================================================
    // ВРЕМЕННЫЙ ФИЛЬТР: записываем ТОЛЬКО первичные нейтроны
    // =========================================================================
    if (pdgCode != 2112 || parentID != -1) {
        return kFALSE; 
    }
    // =========================================================================

    Double_t eLossMeV = edepRaw * 1e3; 

//    cout << "[LAND STEP] Volume: " << vol->GetName() 
//         << " | TrackID: " << curTrackID 
//         << " | PDG: " << pdgCode 
//         << " | ELoss: " << eLossMeV << " MeV" << endl;

    // 3. СКВОЗНОЙ ПЕРЕХВАТ ПАРАМЕТРОВ ШАГА
    TLorentzVector posIn4, momIn4;
    TVirtualMC::GetMC()->TrackPosition(posIn4);
    TVirtualMC::GetMC()->TrackMomentum(momIn4);
*/

    
    Double_t globalZ = posIn4.Z();
    Double_t globalX = posIn4.X();
    Double_t globalY = posIn4.Y();

    // ЖЕЛЕЗОБЕТОННАЯ КИНЕМАТИЧЕСКАЯ ЭКСТРАПОЛЯЦИЯ:
    // Полностью игнорируем капризный posIn4.X() и принудительно рассчитываем 
    // истинную глобальную координату LAB-системы по углам импульса!

/*
    if (momIn4.Pz() > 0.0) {
        globalX = (momIn4.Px() / momIn4.Pz()) * globalZ;
        globalY = (momIn4.Py() / momIn4.Pz()) * globalZ;
    }
*/    

    TVector3 currentPosIn(globalX, globalY, globalZ);
    TVector3 baseMom(momIn4.X(), momIn4.Y(), momIn4.Z());

    Double_t currentTime = TVirtualMC::GetMC()->TrackTime() * 1.0e09;
    Double_t currentLength = TVirtualMC::GetMC()->TrackLength();
    Int_t currentDetId = 33; // Наш изолированный ID детектора LAND

    // 4. Фиксируем точку выхода текущего шага частицы
    TLorentzVector posOut4;
    TVirtualMC::GetMC()->TrackPosition(posOut4);
    
    Double_t globalZ_out = posOut4.Z();
    Double_t globalX_out = posOut4.X();
    Double_t globalY_out = posOut4.Y();
    

//    if(pdgCode == 2112) {cout << "\n test global coord  1 " << pdgCode << "    " << globalZ_out << "    " << globalX_out << "   " <<  curTrackID << "    " << vol->GetName() << endl;}

/*
    if (momIn4.Pz() > 0.0) {
        globalX_out = (momIn4.Px() / momIn4.Pz()) * globalZ_out;
        globalY_out = (momIn4.Py() / momIn4.Pz()) * globalZ_out;
    if(pdgCode == 2112) {cout << " test global coord  2 " << pdgCode << "    " << globalZ_out << "    " << globalX_out << endl;}
    }
*/  

  TVector3 currentPosOut(globalX_out, globalY_out, globalZ_out);

    // 5. Отправляем заполненный глобальный физический хит в FairRootManager
    AddHit(curTrackID, currentDetId, currentPosIn, currentPosOut, baseMom, currentTime, currentLength, edepRaw);

    return kTRUE;
}

void R3BLand::BeginEvent() {
    TClonesArray* activeColl = (TClonesArray*)FairRootManager::Instance()->GetObject("R3BLandPoint");
    if (activeColl) {
        activeColl->Clear();
    }
    if (fLandCollection && fLandCollection != activeColl) {
        fLandCollection->Clear();
    }
}

/*
void R3BLand::BeginEvent() {}
*/

// -----   Сброс массивов в конце каждого события (Как у BmnTOFCalo)   --------
void R3BLand::EndOfEvent() {
//    if (fLandCollection) fLandCollection->Clear();
}


void R3BLand::Reset() {
    TClonesArray* activeColl = (TClonesArray*)FairRootManager::Instance()->GetObject("R3BLandPoint");
    if (activeColl) {
        activeColl->Clear();
    }
    if (fLandCollection && fLandCollection != activeColl) {
        fLandCollection->Clear();
    }
    ResetParameters();
}

/*
void R3BLand::Reset() {
//    if (fLandCollection) fLandCollection->Clear();
    ResetParameters();
}
*/

TClonesArray* R3BLand::GetCollection(Int_t iColl) const {
    return (iColl == 0) ? fLandCollection : nullptr;
}

void R3BLand::Print(Option_t* option) const {
    if (fLandCollection) {
        cout << "[INFO LAND] Зарегистрировано " << fLandCollection->GetEntriesFast() << " МС-точек в событии." << endl;
    }
}

void R3BLand::CopyClones(TClonesArray* cl1, TClonesArray* cl2, Int_t offset) {
    Int_t nEntries = cl1->GetEntriesFast();
    TClonesArray& clref = *cl2;
    for (Int_t i = 0; i < nEntries; i++) {
        R3BLandPoint* oldpoint = (R3BLandPoint*)cl1->At(i);
        Int_t index = oldpoint->GetTrackID() + offset;
        oldpoint->SetTrackID(index);
        new (clref[fPosIndex]) R3BLandPoint(*oldpoint);
        fPosIndex++;
    }
}

// ----- Вспомогательный класс для обхода protected-полей FairMCPoint -----------
struct FairMCPointPhys : public FairMCPoint {
    void ForceUpdate(TVector3 pos, TVector3 mom) {
        fX   = pos.X(); fY   = pos.Y(); fZ   = pos.Z();
        fPx  = mom.X(); fPy  = mom.Y(); fPz  = mom.Z();
    }
};

// -----   Добавление точки строго через глобальный менеджер FairRoot   -------
FairMCPoint* R3BLand::AddHit(Int_t trackID, Int_t detID, TVector3 posIn, TVector3 posOut,
                             TVector3 momIn, Double_t time, Double_t length, Double_t eLoss) {

    // ГАРАНТИЯ ОИЯИ: берём активный массив записи прямо из системного дерева!
    TClonesArray* activeColl = (TClonesArray*)FairRootManager::Instance()->GetObject("R3BLandPoint");
    if (!activeColl) activeColl = fLandCollection; // запасной флаг

    if (activeColl) {
        Int_t size = activeColl->GetEntriesFast();
        
        // 1. Создаем поинт в памяти
        FairMCPoint* point = new ((*activeColl)[size]) FairMCPoint(trackID, detID, posIn, momIn, time, length, eLoss);
        
        // 2. БИНАРНЫЙ ВЗЛОМ: Принудительно перезаписываем координаты и импульсы
        // в защищенные поля через С++ структуру-мост, ликвидируя залипание геометрии!
        if (point) {
            static_cast<FairMCPointPhys*>(point)->ForceUpdate(posIn, momIn);
        }
        
        return point;
    }
    return nullptr;
}


/*
// -----   Добавление точки строго через глобальный менеджер FairRoot   -------
FairMCPoint* R3BLand::AddHit(Int_t trackID, Int_t detID, TVector3 posIn, TVector3 posOut,
                             TVector3 momIn, Double_t time, Double_t length, Double_t eLoss) {

    TClonesArray* activeColl = (TClonesArray*)FairRootManager::Instance()->GetObject("R3BLandPoint");
    if (!activeColl) activeColl = fLandCollection; 

    if (activeColl) {
        Int_t size = activeColl->GetEntriesFast();
        
        // Канонический вызов конструктора FairMCPoint: (trackID, detID, pos, mom, time, length, eLoss)
        // Он сам идеально разложит вектор momIn по внутренним полям fPx, fPy, fPz!
        return new ((*activeColl)[size]) FairMCPoint(trackID, detID, posIn, momIn, time, length, eLoss);
    }
    return nullptr;
}
*/

// -----   Абсолютно всеядный метод CheckIfSensitive по стандарту BM@N   -------
// -----  Public method CheckIfSensitive  ----------------------------------
Bool_t R3BLand::CheckIfSensitive(std::string name)
{
    TString volName = name;
    
    // ПРИНУДИТЕЛЬНО ОЧИЩАЕМ ИМЯ ОТ ИНДЕКСОВ КОПИЙ GEANT4 VMC (например, "padle_h_box_1" -> "padle_h_box")
    Int_t index = volName.Last('_');
    if (index > 0) {
        volName.Remove(index);
    }
    
    // П ПРИНУДИТЕЛЬНО ПЕРЕВОДИМ ИМЯ ОБЪЕМА В НИЖНИЙ РЕГИСТР ДЛЯ ВСЕЯДНОСТИ ПОИСКА!
    volName.ToLower();

    // Проверяем абсолютно все возможные маски имен планок LAND из create_land_geo.C
    if (volName.Contains("box")    || 
        volName.Contains("atrap")  || 
        volName.Contains("padle")  || 
        volName.Contains("paddle") ||
        volName.Contains("scint")  ||
        volName.Contains("layer")  ||
        volName.Contains("land")) 
    {
        return kTRUE; // Объявляем чувствительным (Sensitive) для Geant4 VMC!
    }

    // Все остальные объемы установки (пассивная сталь, кабели) остаются пассивными
    return FairDetector::CheckIfSensitive(name);
}
// -------------------------------------------------------------------------

ClassImp(R3BLand)

