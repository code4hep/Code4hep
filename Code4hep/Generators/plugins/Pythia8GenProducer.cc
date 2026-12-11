//---------------------------------------------------------------------------//
//! \file Code4hep/Generators/plugins/Pythia8GenProducer.cc
//---------------------------------------------------------------------------//
#include "Code4hep/Generators/Pythia8Generator.h"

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
#include <string>
#include <utility>
#include <vector>

namespace
{
constexpr auto productInstance = "MCParticles";
}

//---------------------------------------------------------------------------//
/*!
 * Producer that generates Pythia8 events with c4h::Pythia8Generator and puts
 * the resulting edm4hep::MCParticleCollection into the edm::Event.
 *
 * A single Pythia8::Pythia instance is not thread safe, so this is a
 * edm::one producer.
 */
class Pythia8GenProducer final : public edm::one::EDProducer<>
{
public:
  explicit Pythia8GenProducer(const edm::ParameterSet& pset);
  ~Pythia8GenProducer() override = default;

  static void fillDescriptions(edm::ConfigurationDescriptions& descriptions);

private:
  void produce(edm::Event& event, const edm::EventSetup&) override;

private:
  c4h::Pythia8Generator generator_;
};

//---------------------------------------------------------------------------//
Pythia8GenProducer::Pythia8GenProducer(const edm::ParameterSet& pset)
  : generator_(pset)
{
  edm::Service<edm::RandomNumberGenerator> rng;
  if (!rng.isAvailable())
  {
    throw cms::Exception("Configuration")
      << "Pythia8GenProducer requires RandomNumberGeneratorService";
  }

  produces<edm4hep::MCParticleCollection>(productInstance);
}

//---------------------------------------------------------------------------//
void Pythia8GenProducer::produce(edm::Event& event, const edm::EventSetup&)
{
  edm::Service<edm::RandomNumberGenerator> rng;
  CLHEP::HepRandomEngine* engine = &rng->getEngine(event.streamID());

  event.put(generator_(engine), productInstance);
}

//---------------------------------------------------------------------------//
void Pythia8GenProducer::fillDescriptions(
    edm::ConfigurationDescriptions& descriptions)
{
  edm::ParameterSetDescription desc;
  desc.setComment(
      "Generates Pythia8 events and produces EDM4hep MC particles.");

  desc.add<std::vector<std::string>>("Pythia8Parameters")
      ->setComment("Pythia8 settings passed to Pythia::readString, in order");

  descriptions.addDefault(desc);
}

//---------------------------------------------------------------------------//
DEFINE_FWK_MODULE(Pythia8GenProducer);
