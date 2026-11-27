void plot_tail_particles() {
    // Подключаем массив GeoTracks
    TClonesArray* geoTracks = nullptr;
    bmndata->SetBranchAddress("GeoTracks", &geoTracks);

    Long64_t nEntries = bmndata->GetEntries();
    cout << "Анализ... Всего событий: " << nEntries << endl;

    // Создаем гистограмму для PDG кодов
    TH1F *hTailPDG = new TH1F("hTailPDG", "PDG codes of particles in the time tail;PDG Code;Entries", 6000, -3000, 3000);

    // Настраиваем формулы ROOT для чтения параметров точек калориметра
    TTreeFormula* fTimeInForm = new TTreeFormula("fTimeIn", "TOFCaloPoint.fTimeIn", bmndata);
    TTreeFormula* fTimeOutForm = new TTreeFormula("fTimeOut", "TOFCaloPoint.fTimeOut", bmndata);
    TTreeFormula* fTrackIDForm = new TTreeFormula("fTrackID", "TOFCaloPoint.fTrackID", bmndata);

    for (Long64_t i = 0; i < nEntries; i++) {
        bmndata->GetEntry(i);
        if (!geoTracks) continue;

        // Обновляем формулы для текущего события
        fTimeInForm->UpdateFormulaLeaves();
        fTimeOutForm->UpdateFormulaLeaves();
        fTrackIDForm->UpdateFormulaLeaves();

        // Узнаем, сколько точек калориметра в этом событии
        int nPoints = fTimeInForm->GetNdata();
        int nGeoTracks = geoTracks->GetEntriesFast();

        for (int j = 0; j < nPoints; j++) {
            double tIn = fTimeInForm->EvalInstance(j);
            double tOut = fTimeOutForm->EvalInstance(j);
            int trackId = fTrackIDForm->EvalInstance(j);

            double dt = tOut - tIn;

            // Условие отбора: прилетели рано (tIn < 100), но блуждали долго (dt > 100)
            if (tIn < 100.0 && dt > 100.0) {
                if (trackId < 0) continue;

                // Ищем соответствующий трек в GeoTracks по ID
                for (int k = 0; k < nGeoTracks; k++) {
                    auto* geoTrack = (TGeoTrack*)geoTracks->At(k);
                    if (!geoTrack) continue;

                    if (geoTrack->GetId() == trackId) {
                        int pdgCode = geoTrack->GetPDG();
                        hTailPDG->Fill(pdgCode);
                        break; 
                    }
                }
            }
        }
    }

    TCanvas *c1 = new TCanvas("c1", "Tail Particles Analysis", 800, 600);
    c1->SetLogy(1); 
    hTailPDG->SetFillColor(kBlue - 7);
    hTailPDG->Draw();
    
    cout << "Популярные PDG коды в физике высоких энергий:" << endl;
    cout << " 2112 : Нейтрон" << endl;
    cout << " 2212 : Протон" << endl;
    cout << "   22 : Гамма-квант (фотон)" << endl;
    cout << "   11 : Электрон" << endl;
}

