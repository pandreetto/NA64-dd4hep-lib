#include "XML/Utilities.h"
#include "DD4hep/DetFactoryHelper.h"
#include "DDRec/DetectorData.h"

#include <format>

using namespace dd4hep;

static Ref_t create_element(Detector& theDetector, xml_h xml_ent, SensitiveDetector sens_det)
{
    xml_det_t x_det = xml_ent;
    sens_det.setType( "SRD" );

    const double defWidth = theDetector.constant<double>("SRDDefWidth");
    const double defHeight = theDetector.constant<double>("SRDDefHeight");
    const double defCounterDepth = theDetector.constant<double>("SRDDefCounterDepth");
    const double defConvDepth1 = theDetector.constant<double>("SRDDefConvDepth1");
    const double defConvDepth2 = theDetector.constant<double>("SRDDefConvDepth2");

    const int defLayers1 = theDetector.constant<int>("SRDDefLayers1");
    const int defLayers2 = theDetector.constant<int>("SRDDefLayers2");

    DetElement subdet(x_det.nameStr(), x_det.id());
    Volume envelope = dd4hep::xml::createPlacedEnvelope(theDetector, xml_ent, subdet);
    dd4hep::xml::setDetectorTypeFlag(xml_ent, subdet);

    for (xml_coll_t modItem(xml_ent, _U(module)); modItem; modItem++)
    {
        xml_comp_t module(modItem);
        const double PosX = module.attr<double>(_Unicode(posx), 0.0);
        const double PosZ = module.attr<double>(_Unicode(posz), 0.0);
        const double Witdh = module.attr<double>(_Unicode(width), defWidth);
        const double Height = module.attr<double>(_Unicode(height), defHeight);
        const double CounterDepth = module.attr<double>(_Unicode(counterDepth), defCounterDepth);
        const double ConvDepth1 = module.attr<double>(_Unicode(convDepth1), defConvDepth1);
        const double ConvDepth2 = module.attr<double>(_Unicode(convDepth2), defConvDepth2);

        const double Depth = 0.0; //TODO missing values

        Assembly modAss { std::format("SRDAssembly_{}", module.id()) };

        Box countBox { Witdh * 0.5, Height * 0.5, CounterDepth * 0.5 };
        Volume countVol { "STDCounterVol", countBox, theDetector.material("Calo scintillator") };  // TODO check material

        Box convBox1 { Witdh * 0.5, Height * 0.5, ConvDepth1 * 0.5 };
        Volume convVol1 { "SRDConvVol1", convBox1, theDetector.material("Lead") };
        Box convBox2 { Witdh * 0.5, Height * 0.5, ConvDepth2 * 0.5 };
        Volume convVol2 { "SRDConvVol2", convBox2, theDetector.material("Lead") };

        for (int layer = 0; layer < defLayers1; layer++)
        {
            auto countPos = Position(0.0, 0.0, 0.0);                                               // TODO missing z pos
            auto countPlaced = modAss.placeVolume(countVol, layer, countPos);
            countPlaced.addPhysVolID("system", x_det.id());
            countPlaced.addPhysVolID("moduleid", module.id());
            countPlaced.addPhysVolID("layerid", layer);

            auto convPos = Position(0.0, 0.0, 0.0);                                                // TODO missing z pos
            modAss.placeVolume(convVol1, layer, convPos);
        }

        for (int layer = defLayers1; layer < defLayers2; layer++)
        {
            auto countPos = Position(0.0, 0.0, 0.0);                                               // TODO missing z pos
            auto countPlaced = modAss.placeVolume(countVol, layer, countPos);
            countPlaced.addPhysVolID("system", x_det.id());
            countPlaced.addPhysVolID("moduleid", module.id());
            countPlaced.addPhysVolID("layerid", layer);

            auto convPos = Position(0.0, 0.0, 0.0);                                                // TODO missing z pos
            modAss.placeVolume(convVol2, layer, convPos);
        }

        auto mpos = Position(PosX, 0.0, PosZ);
        PlacedVolume modPlaced = envelope.placeVolume(modAss, mpos);
    }

    return subdet;
}

DECLARE_DETELEMENT(NA64SRD_base, create_element)
