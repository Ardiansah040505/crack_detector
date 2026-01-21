#ifndef ACTIONINITIALIZATION_HH
#define ACTIONINITIALIZATION_HH 1

#include "G4VUserActionInitialization.hh"

class ActionInitialization : public G4VUserActionInitialization
{
    public :
        ActionInitialization();
        ~ActionInitialization() override ;

        void Build() const override ; 
};


#endif