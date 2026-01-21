#include "RunAction.hh"

std::ofstream RunAction::fOutputFile;

RunAction::RunAction()
{
}

RunAction::~RunAction()
{
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    fOutputFile.open("Spectrum.csv");
    fOutputFile << "EventID,Energy_MeV\n";
}

void RunAction::EndOfRunAction(const G4Run*)
{
    fOutputFile.close();
}

std::ofstream& RunAction::GetOutputFile()
{
    return fOutputFile;
}
