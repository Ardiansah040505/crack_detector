#include "PrimaryGeneratorAction.hh"

#include "G4ParticleGun.hh"
#include "G4Gamma.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"

#include "Randomize.hh"
#include <cmath>

PrimaryGeneratorAction::PrimaryGeneratorAction()
: G4VUserPrimaryGeneratorAction(),
  fParticleGun(nullptr)
{
    fParticleGun = new G4ParticleGun(1);
    fParticleGun->SetParticleDefinition(G4Gamma::Definition());
    fParticleGun->SetParticleEnergy(0.662*MeV);

    // posisi sumber tetap
    fParticleGun->SetParticlePosition(G4ThreeVector(0., 0., 0*cm));
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fParticleGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event)
{
    G4double thetaMax = 10.*deg;

    G4double costheta = 1.0 - (1.0 - std::cos(thetaMax)) * G4UniformRand();
    G4double sintheta = std::sqrt(1.0 - costheta*costheta);
    G4double phi = 2.0 * CLHEP::pi * G4UniformRand();

    // langsung ke +Z (pipa)
    G4ThreeVector dir(
        sintheta * std::cos(phi),
        sintheta * std::sin(phi),
        -costheta
    );

    fParticleGun->SetParticleMomentumDirection(dir);
    fParticleGun->GeneratePrimaryVertex(event);
}