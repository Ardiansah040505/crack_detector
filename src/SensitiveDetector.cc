#include "SensitiveDetector.hh"
#include "RunAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4Gamma.hh"
#include "G4SystemOfUnits.hh"

// ================= Constructor / Destructor =================

SensitiveDetector::SensitiveDetector(const G4String& name)
: G4VSensitiveDetector(name)
{
}

SensitiveDetector::~SensitiveDetector()
{
}

// ================= Process Hits =================

G4bool SensitiveDetector::ProcessHits(G4Step* step, G4TouchableHistory*)
{
    auto track = step->GetTrack();

    // Hanya gamma
    if (track->GetParticleDefinition() != G4Gamma::Definition())
        return false;

    // Hanya step pertama masuk volume
    if (step->GetPreStepPoint()->GetStepStatus() != fGeomBoundary)
        return false;

    // Energi gamma
    G4double energy = step->GetPreStepPoint()->GetKineticEnergy();

    // Tulis ke CSV
    auto& file = RunAction::GetOutputFile();
    file << EventAction::GetEventID() << ","
         << energy/MeV << "\n";

    return true;
}
