//---------------------------------------------------------------------------//
//! \file Code4hep/Generators/plugins/MCParticleGenProducer.cc
//---------------------------------------------------------------------------//
#include "Code4hep/Generators/MCParticleGenerator.h"

#include "FWCore/AbstractServices/interface/RandomNumberGenerator.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/Framework/interface/MakerMacros.h"
#include "FWCore/Framework/interface/one/EDProducer.h"
#include "FWCore/ParameterSet/interface/ConfigurationDescriptions.h"
#include "FWCore/ParameterSet/interface/ParameterSet.h"
#include "FWCore/ParameterSet/interface/ParameterSetDescription.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Utilities/interface/Exception.h"

#include <edm4hep/MCParticleCollection.h>

#include <memory>
#include <utility>
#include <vector>

namespace
{
constexpr auto productInstance = "MCParticles";
}

//---------------------------------------------------------------------------//
/*!
 * Producer that runs the c4h::MCParticleGenerator particle gun and puts the
 * resulting edm4hep::MCParticleCollection into the edm::Event.
 *
 * Requires the RandomNumberGeneratorService with an engine configured for
 * this module label.
 */
class MCParticleGenProducer final : public edm::one::EDProducer<>
{
public:
  explicit MCParticleGenProducer(const edm::ParameterSet& pset);
  ~MCParticleGenProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);

private:
  void produce(edm::Event& event, const edm::EventSetup&) override;

private:
  c4h::MCParticleGenerator generator_;
};

//---------------------------------------------------------------------------//
MCParticleGenProducer::MCParticleGenProducer(const edm::ParameterSet& pset)
  : generator_(pset)
{
  edm::Service<edm::RandomNumberGenerator> rng;
  if (!rng.isAvailable())
  {
    throw cms::Exception("Configuration")
      << "MCParticleGenProducer requires RandomNumberGeneratorService";
  }

  produces<edm4hep::MCParticleCollection>(productInstance);
}

//---------------------------------------------------------------------------//
void MCParticleGenProducer::produce(edm::Event& event, const edm::EventSetup&)
{
  edm::Service<edm::RandomNumberGenerator> rng;
  CLHEP::HepRandomEngine* engine = &rng->getEngine(event.streamID());

  event.put(generator_(engine), productInstance);
}

//---------------------------------------------------------------------------//
void MCParticleGenProducer::fillDescriptions(
    edm::ConfigurationDescriptions& descriptions)
{
  edm::ParameterSetDescription desc;
  desc.setComment(
      "Particle gun sampling uniformly in (pt, eta, phi) with a Gaussian "
      "smeared vertex; produces EDM4hep MC particles.");

  desc.addUntracked<int>("Verbosity", 0);
  desc.addUntracked<int>("PartID", 13)->setComment("PDG code of the particle");
  desc.add<int>("Multiplicity", 1)
      ->setComment("Number of particles per event (non-negative)");
  desc.add<double>("Time", 0.0)->setComment("Production time [ns]");
  desc.add<double>("MinPt", 10.0)->setComment("[GeV]");
  desc.add<double>("MaxPt", 10.0)->setComment("[GeV]");
  desc.add<double>("MinEta", -2.5);
  desc.add<double>("MaxEta", 2.5);
  desc.add<double>("MinPhi", -3.14159265359)->setComment("[rad]");
  desc.add<double>("MaxPhi", 3.14159265359)->setComment("[rad]");
  desc.add<std::vector<double>>("Vertex", {0.0, 0.0, 0.0})
      ->setComment("Mean vertex position (x, y, z) [cm]");
  desc.add<std::vector<double>>("VertexSigma", {0.0, 0.0, 0.0})
      ->setComment("Gaussian vertex sigma (x, y, z) [cm]");

  descriptions.addDefault(desc);
}

//---------------------------------------------------------------------------//
DEFINE_FWK_MODULE(MCParticleGenProducer);
