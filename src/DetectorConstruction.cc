#include "DetectorConstruction.hh"

#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4Element.hh"

#include "G4Box.hh"
#include "G4Tubs.hh"
#include "G4SubtractionSolid.hh"
#include "G4SystemOfUnits.hh"

#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4SDManager.hh"
#include "SensitiveDetector.hh"
#include "G4VisAttributes.hh"

#include "G4RotationMatrix.hh"

// ================= Constructor / Destructor =================

DetectorConstruction::DetectorConstruction()
: G4VUserDetectorConstruction()
{
}

DetectorConstruction::~DetectorConstruction()
{
}

// ================= Construct =================

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    defineMaterials();
    return ConstructWorld();
}

// ================= Materials =================

void DetectorConstruction::defineMaterials()
{
    auto nist = G4NistManager::Instance();

    fAir    = nist->FindOrBuildMaterial("G4_AIR");
    fCesium = nist->FindOrBuildMaterial("G4_Cs");
    fNaiTl  = nist->FindOrBuildMaterial("G4_SODIUM_IODIDE");

    auto elAl = new G4Element("Aluminium", "Al", 13., 26.98*g/mole);

    fDuralumin = new G4Material("Duralumin", 2.77*g/cm3, 1);
    fDuralumin->AddElement(elAl, 100*perCent);
}

// ================= Geometry =================

G4VPhysicalVolume* DetectorConstruction::ConstructWorld()
{
    // -------- World --------
    auto solidWorld = new G4Box("WorldSolid", 50*cm, 50*cm, 50*cm);
    auto logicWorld = new G4LogicalVolume(solidWorld, fAir, "WorldLV");

    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());


    auto physWorld = new G4PVPlacement(
        nullptr,
        G4ThreeVector(),
        logicWorld,
        "WorldPV",
        nullptr,
        false,
        0
    );

    // -------- Source --------
    auto solidSource = new G4Box("SourceSolid", 0.5*cm, 0.5*cm, 0.1*cm);
    auto logicSource = new G4LogicalVolume(solidSource, fCesium, "SourceLV");

    auto sourceVis = new G4VisAttributes(G4Colour::Blue());
    logicSource->SetVisAttributes(sourceVis);

    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0,0,0),
        logicSource,
        "SourcePV",
        logicWorld,
        false,
        0
    );

    // -------- NaI Detector --------
    auto solidNaI = new G4Tubs(
        "NaISolid",
        0.0,
        2.5*cm,
        2.5*cm,
        0.0,
        360.0*deg
    );

    auto logicNaI = new G4LogicalVolume(solidNaI, fNaiTl, "NaILV");

    auto naiVis = new G4VisAttributes(G4Colour::Green());
    logicNaI->SetVisAttributes(naiVis);
    
    new G4PVPlacement(
        nullptr,
        G4ThreeVector(0,0,6.0*cm),
        logicNaI,
        "NaIPV",
        logicWorld,
        false,
        0
    );

    // -------- Sensitive Detector --------
    auto sdManager = G4SDManager::GetSDMpointer();
    auto naiSD = new SensitiveDetector("NaISD");
    sdManager->AddNewDetector(naiSD);
    logicNaI->SetSensitiveDetector(naiSD);

    // -------- Pipe --------
    auto solidPipe = new G4Tubs(
        "PipeSolid",
        3.0*cm,
        4.0*cm,
        5.0*cm,
        0.0*deg,
        360.0*deg
    );

    auto logicPipe = new G4LogicalVolume(solidPipe, fDuralumin, "PipeLV");

    auto pipeRot = new G4RotationMatrix();
    pipeRot->rotateX(90*deg);

    auto pipeVis = new G4VisAttributes(G4Colour::Red());
    logicPipe->SetVisAttributes(pipeVis);

    new G4PVPlacement(
        pipeRot,
        G4ThreeVector(0,0,-6.0*cm),
        logicPipe,
        "PipePV",
        logicWorld,
        false,
        0
    );

    return physWorld;
}
