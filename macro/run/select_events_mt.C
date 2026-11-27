#include <TChain.h>
#include <TFile.h>
#include <TH1D.h>
#include <TROOT.h>
#include <ROOT/TTreeProcessorMT.hxx>
#include <ROOT/TThreadedObject.hxx>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>
#include <TTreeReaderValue.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <atomic>

//void select_events_mt(const char* filepattern = "newdata/Li_3_3GeV5000000_HyperNIS_20k_v3_[1-1].root", int nThreads = 16) {
void select_events_mt(const char* filepattern = "Li_3_3GeV5000000_HyperNIS_20k_v3*.root", 
                      int nThreads = 16, 
                      Long64_t maxEvents = -1) {

    // 1. Включаем многопоточность в ROOT (nThreads = 0 займет все доступные ядра узла)
    ROOT::EnableImplicitMT(nThreads);

    std::atomic<Long64_t> selectedEvents(0);
    std::atomic<Long64_t> processedEvents(0);



    TChain *chain = new TChain("bmndata");
    int nFiles = chain->Add(filepattern);

    if (nFiles == 0) {
        std::cerr << "Ошибка: файлы не найдены!" << std::endl;
        return;
    }
    std::cout << "Подключено файлов: " << nFiles << " | Потоков: " << ROOT::GetThreadPoolSize() << std::endl;

    // 2. Потокобезопасная гистограмма и атомарный счетчик
    ROOT::TThreadedObject<TH1D> h_neu_lab_mt("h_neu_lab", "neutron momentum; p, GeV/c; N_{events}", 100, 0., 10.);
//    std::atomic<Long64_t> selectedEvents(0);

    // 3. Описываем логику обработки одного блока данных (лямбда-функция для одного потока)
    auto processBatch = [&](TTreeReader &reader) {
        // Получаем локальную копию гистограммы для текущего потока
        auto h_neu_lab = h_neu_lab_mt.Get();

        // Инициализируем ридеры веток внутри потока
        TTreeReaderArray<Int_t> mcPdg(reader, "MCTrack.fPdgCode");
        TTreeReaderArray<Int_t> mcMother(reader, "MCTrack.fMotherId");

        TTreeReaderArray<Int_t> cscTrackID(reader, "CSCPoint.fTrackID");
        TTreeReaderArray<Double32_t> cscX(reader, "CSCPoint.fX");

        TTreeReaderArray<Int_t> tofCaloTrackID(reader, "TOFCaloPoint.fTrackID");

        TTreeReaderArray<Int_t> landTrackID(reader, "R3BLandPoint_1.fTrackID");
        TTreeReaderArray<Double32_t> landPx(reader, "R3BLandPoint_1.fPx");
        TTreeReaderArray<Double32_t> landPy(reader, "R3BLandPoint_1.fPy");
        TTreeReaderArray<Double32_t> landPz(reader, "R3BLandPoint_1.fPz");

        TTreeReaderValue<Double_t> eventWeight(reader, "MCEventHeader.fB");

        Long64_t localSelected = 0;

        int ievent = 0;

//        while (reader.Next()) {

        while (reader.Next()) {
            if (maxEvents > 0 && processedEvents.fetch_add(1, std::memory_order_relaxed) >= maxEvents) {
                break;
                              }

            std::vector<Int_t> protonIndices;
            Int_t neutronIndex = -1;
//            Double_t weight;
            Double_t weight = *eventWeight;

            // 1. Ищем первичные протоны и нейтрон
            for (size_t i = 0; i < mcPdg.GetSize(); ++i) {
                if (mcMother[i] == -1) {
                    if (mcPdg[i] == 2212) {
                        protonIndices.push_back(i);
                    } else if (mcPdg[i] == 2112) {
                        neutronIndex = i;
                    }
                }
            }

            if (protonIndices.size() != 2 || neutronIndex == -1) continue;

            Int_t p1_idx = protonIndices[0];
            Int_t p2_idx = protonIndices[1];

            // 2. Проверяем попадание протонов в разные плечи CSC
            bool p1_left = false, p1_right = false;
            bool p2_left = false, p2_right = false;

            for (size_t i = 0; i < cscTrackID.GetSize(); ++i) {
                if (cscTrackID[i] == p1_idx) {
                    if (cscX[i] > 0) p1_left = true;
                    if (cscX[i] < 0) p1_right = true;
                }
                if (cscTrackID[i] == p2_idx) {
                    if (cscX[i] > 0) p2_left = true;
                    if (cscX[i] < 0) p2_right = true;
                }
            }

            if (!((p1_left && p2_right) || (p1_right && p2_left))) continue;

            // 3. Проверяем попадание обоих протонов в TOFCalo
            bool p1_tof = false;
            bool p2_tof = false;

            for (size_t i = 0; i < tofCaloTrackID.GetSize(); ++i) {
                if (tofCaloTrackID[i] == p1_idx) p1_tof = true;
                if (tofCaloTrackID[i] == p2_idx) p2_tof = true;
                if (p1_tof && p2_tof) break;
            }

            if (!p1_tof || !p2_tof) continue;

            // 4. Проверяем попадание нейтрона в R3BLandPoint
            bool neutronOk = false;
            double neutron_px = 0.0, neutron_py = 0.0, neutron_pz = 0.0;

            for (size_t i = 0; i < landTrackID.GetSize(); ++i) {
                if (landTrackID[i] == neutronIndex) {
                    neutronOk = true;
                    neutron_px = landPx[i];
                    neutron_py = landPy[i];
                    neutron_pz = landPz[i];
                    break;
                }
            }

            if (neutronOk) {
                localSelected++;
                double neutron_p = std::sqrt(neutron_px * neutron_px + neutron_py * neutron_py + neutron_pz * neutron_pz);
                std::cout << "Event " << reader.GetCurrentEntry() << " | neutron_p = " << neutron_p
                      << "   weight = " << *eventWeight << "    " << weight << std::endl;
                h_neu_lab->Fill(neutron_p,weight);
            }

        cout << " Nevent = " << ievent << endl;
        ievent++;
        if(ievent > 500) { cout <<  ievent  << "   ievent > 2000" << endl;break;}

        }

        // Прибавляем локальный счетчик потока к общему атомарному счетчику
        selectedEvents += localSelected;
    };

    // 4. Запускаем многопоточную обработку по всей цепочке файлов
    ROOT::TTreeProcessorMT processor(*chain);
    processor.Process(processBatch);

    // 5. Объединяем гистограммы со всех потоков в одну
    auto h_neu_lab_merged = h_neu_lab_mt.Merge();

    TFile *file_acc_study = new TFile("output_acc1.root", "RECREATE");
    h_neu_lab_merged->Write();
    file_acc_study->Close();

    std::cout << "Всего событий в файлах: " << chain->GetEntries() << std::endl;
    std::cout << "Проверено событий: " << (maxEvents > 0 ? std::min(processedEvents.load(), chain->GetEntries()) : chain->GetEntries()) << std::endl;
    std::cout << "Отобрано событий: " << selectedEvents.load() << std::endl;
}

