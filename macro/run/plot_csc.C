#include <TFile.h>
#include <TTree.h>
#include <TClonesArray.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <iostream>

void plot_csc() {
    // 1. Открываем файл и дерево
    TFile *file = TFile::Open("Li_3_3GeV5000000_HyperNIS.root"); // Укажите ваше имя файла
    if (!file || file->IsZombie()) return;
    
    TTree *tree = (TTree*)file->Get("bmndata");
    if (!tree) return;

    // 2. Инициализируем массивы (имена классов BmnMCTrack/BmnCSCPoint могут отличаться в вашей версии)
    TClonesArray *mcTracks = new TClonesArray("BmnMCTrack"); 
    TClonesArray *cscPoints = new TClonesArray("BmnCSCPoint"); 

    tree->SetBranchAddress("MCTrack", &mcTracks);
    tree->SetBranchAddress("CSCPoint", &cscPoints); // Убедитесь, что бранч называется именно так

    // 3. Создаем гистограмму для распределения fPx
    // Параметры: имя, титул, количество бинов, нижняя граница, верхняя граница
    TH1F *hPx = new TH1F("hPx", "CSCPoint fPx for Protons (PDG 2212);Px (GeV/c);Entries", 100, -2.0, 2.0);

    Long64_t nEntries = tree->GetEntries();

    // 4. Главный цикл по событиям
    for (Long64_t i = 0; i < nEntries; i++) {
        tree->GetEntry(i);
        
        int nTracks = mcTracks->GetEntriesFast();
        int nPoints = cscPoints->GetEntriesFast();
        
        // Цикл по всем хитам (точкам) в текущем событии
        for (int k = 0; k < nPoints; k++) {
            auto* point = (BmnCSCPoint*)cscPoints->At(k);
            if (!point) continue;
            
            // Получаем ID трека, который оставил эту точку
            int trackId = point->GetTrackID(); 
            
            // Проверка на валидность индекса трека (чтобы не выйти за пределы массива)
            if (trackId < 0 || trackId >= nTracks) continue;
            
            auto* track = (BmnMCTrack*)mcTracks->At(trackId);
            if (!track) continue;
            
            // Проверяем, является ли частица протоном (PDG == 2212)
            if (track->GetPdgCode() == 2212) {
                // Наполняем гистограмму значением fPx из точки
                hPx->Fill(point->GetPx()); 
            }
        }
        
        mcTracks->Clear();
        cscPoints->Clear();
    }

    // 5. Отрисовка гистограммы
    TCanvas *c1 = new TCanvas("c1", "Canvas", 800, 600);
    hPx->SetLineColor(kBlue);
    hPx->SetLineWidth(2);
    hPx->Draw();
    
    // Сохраняем результат в файл
    c1->SaveAs("csc_px_protons.png");
}

