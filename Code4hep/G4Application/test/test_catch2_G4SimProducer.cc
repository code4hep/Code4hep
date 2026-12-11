#include "catch2/catch_all.hpp"
#include "FWCore/TestProcessor/interface/TestProcessor.h"
#include "FWCore/Utilities/interface/Exception.h"

// Geant4 supports only one G4MTRunManager per process, and constructing a
// second one (even after the first is deleted) segfaults. Every
// edm::test::TestProcessor built from this configuration creates one, so each
// TEST_CASE below must run in its own process. CMakeLists.txt registers one
// CTest entry per TEST_CASE, each running this binary with only that test case
// selected.
//
// Rules for adding tests:
//   - Build exactly one TestProcessor per TEST_CASE.
//   - Do not use SECTIONs: Catch2 reruns the TEST_CASE body for each one.
//   - Add the new TEST_CASE name to the list in CMakeLists.txt.
//   - Avoid ',' '[' ']' '*' '~' and '\' in names (Catch2 test-spec syntax).

static constexpr auto s_tag = "[G4SimProducer]";

namespace {

  edm::test::TestProcessor::Config makeConfig() {
    const std::string baseConfig{
        R"_(from FWCore.TestProcessor.TestProcess import *
process = TestProcess()
process.toTest = cms.EDProducer("G4SimProducer",
    maxEvents = cms.int32(1),
    generator = cms.InputTag("gen", "MCParticles"),
    Physics = cms.PSet(
        type = cms.string('FTFP_BERT')
    ),
    Detector = cms.PSet(
        gdml = cms.FileInPath('Code4hep/G4Application/test/simple-cms.gdml')
    )
 )
process.moduleToTest(process.toTest)
)_"};
    return edm::test::TestProcessor::Config{baseConfig};
  }

  // Turns an accidental second Geant4 setup in one process (for example, running
  // the binary with no test filter) into a clear test failure instead of a
  // segfault inside Geant4.
  void requireFirstTestProcessorInProcess() {
    static bool alreadyUsed = false;
    INFO(
        "Only one G4SimProducer TestProcessor may be created per process (Geant4 allows one "
        "G4MTRunManager per process). Run a single test case, e.g. via ctest or by passing its name.");
    REQUIRE_FALSE(alreadyUsed);
    alreadyUsed = true;
  }

}  // namespace

TEST_CASE("base configuration is OK", s_tag) {
  requireFirstTestProcessorInProcess();
  auto config = makeConfig();
  REQUIRE_NOTHROW(edm::test::TestProcessor(config));
}

TEST_CASE("No event data", s_tag) {
  requireFirstTestProcessorInProcess();
  auto config = makeConfig();
  edm::test::TestProcessor tester(config);

  // produce() reads the "gen:MCParticles" collection, which is not provided
  // here, so the event is expected to throw (product not found).
  REQUIRE_THROWS_AS(tester.test(), cms::Exception);
}

TEST_CASE("beginJob and endJob only", s_tag) {
  requireFirstTestProcessorInProcess();
  auto config = makeConfig();
  edm::test::TestProcessor tester(config);

  REQUIRE_NOTHROW(tester.testBeginAndEndJobOnly());
}

TEST_CASE("Run with no LuminosityBlocks", s_tag) {
  requireFirstTestProcessorInProcess();
  auto config = makeConfig();
  edm::test::TestProcessor tester(config);

  REQUIRE_NOTHROW(tester.testRunWithNoLuminosityBlocks());
}

TEST_CASE("LuminosityBlock with no Events", s_tag) {
  requireFirstTestProcessorInProcess();
  auto config = makeConfig();
  edm::test::TestProcessor tester(config);

  REQUIRE_NOTHROW(tester.testLuminosityBlockWithNoEvents());
}
