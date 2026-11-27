Bool_t R3BLand::ProcessHits(FairVolume *vol)
{
    if (gMC->IsTrackEntering()) {
        fELoss = 0.;
        fTime = gMC->TrackTime() * 1.e-09;
        gMC->TrackPosition(fPosIn);
    }

    fELoss += gMC->Edep();

    if (gMC->IsTrackExiting() ||
        gMC->IsTrackStop() ||
        gMC->IsTrackDisappeared()) {

        gMC->TrackPosition(fPosOut);

        AddPoint(
            gMC->GetStack()->GetCurrentTrackNumber(),
            vol->getMCid(),
            fPosIn,
            fPosOut,
            fTime,
            gMC->TrackLength(),
            fELoss
        );

        return kTRUE;
    }

    return kTRUE;
}


