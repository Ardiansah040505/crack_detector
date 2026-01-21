#ifndef PRIMARY_GENERATOR_ACTION_HH
#define PRIMARY_GENERATOR_ACTION_HH 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "G4Event.hh"

class G4ParticleGun;
class G4Event;

class PrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction
{
    public :
        PrimaryGeneratorAction();
        ~PrimaryGeneratorAction() override ;

        void GeneratePrimaries(G4Event*) override ;
    
    private :
        G4ParticleGun* fParticleGun;
};



#endif