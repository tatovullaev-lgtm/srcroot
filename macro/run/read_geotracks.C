void read_geotracks() {
    // Подключаем массивы данных из дерева bmndata
    TClonesArray* points = nullptr;
    TClonesArray* geoTracks = nullptr;

    bmndata->SetBranchAddress("TOFCaloPoint", &points);
    bmndata->SetBranchAddress("GeoTracks", &geoTracks);

    Long64_t nEntries = bmndata->GetEntries();
    cout << "Всего событий в файле: " << nEntries << endl;

    // Создаем гистограмму для ID частиц (PDG кодов)
    TH1F *hPDG = new TH1F("hPDG", "PDG code of particles in TOFCalo;PDG Code;Entries", 6000, -3000, 3000);

    // Цикл по всем событиям
    for (Long64_t i = 0; i < nEntries; i++) {
        bmndata->GetEntry(i);
        if (!points || !geoTracks) continue;

        int nPoints = points->GetEntriesFast();
        int nGeoTracks = geoTracks->GetEntriesFast();

        // Цикл по всем точкам калориметра в текущем событии
        for (int j = 0; j < nPoints; j++) {
            auto* point = (FairMCPoint*)points->At(j);
            if (!point) continue;

            // Извлекаем Track ID (номер родительского трека для этой точки)
            int trackId = point->GetTrackID(); 

            // Ищем этот трек в массиве GeoTracks
            for (int k = 0; k < nGeoTracks; k++) {
                auto* geoTrack = (TGeoTrack*)geoTracks->At(k);
                if (!geoTrack) continue;

                // Сопоставляем индексы
                if (geoTrack->GetId() == trackId) {
                    int pdgCode = geoTrack->GetPDG(); // Получаем тип частицы
                    hPDG->Fill(pdgCode);
                    break; 
                }
            }
        }
    }

    // Рисуем гистограмму распределения типов частиц, попавших в калориметр
    hPDG->Draw();
}

