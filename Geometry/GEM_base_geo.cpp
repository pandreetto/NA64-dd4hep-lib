#include "XML/Utilities.h"
#include "DD4hep/DetFactoryHelper.h"
#include "DDRec/DetectorData.h"

#include <format>

using namespace dd4hep;

static Ref_t create_element(Detector& theDetector, xml_h xml_ent, SensitiveDetector sens_det)
{
    xml_det_t x_det = xml_ent;
    sens_det.setType( "GEM" );

    const double defWidth = theDetector.constant<double>("GEMDefWidth");
    const double defHeight = theDetector.constant<double>("GEMDefHeight");
    const double defDepth = theDetector.constant<double>("GEMDefDepth");
    const double defBodyDepth = theDetector.constant<double>("GEMDefBodyDepth");
    const double defCopperThick = theDetector.constant<double>("GEMDefCopperThickness");

    DetElement subdet(x_det.nameStr(), x_det.id());
    Volume envelope = dd4hep::xml::createPlacedEnvelope(theDetector, xml_ent, subdet);
    dd4hep::xml::setDetectorTypeFlag(xml_ent, subdet);

    for (xml_coll_t modItem(xml_ent, _U(module)); modItem; modItem++)
    {
        xml_comp_t module(modItem);
        const double PosX = module.attr<double>(_Unicode(posx), 0.0);
        const double PosY = module.attr<double>(_Unicode(posy), 0.0);
        const double PosZ = module.attr<double>(_Unicode(posz), 0.0);
        const double RotX = module.attr<double>(_Unicode(rotx), 0.0);
        const double RotY = module.attr<double>(_Unicode(roty), 0.0);
        const double RotZ = module.attr<double>(_Unicode(rotz), 0.0);
        const double Witdh = module.attr<double>(_Unicode(width), defWidth);
        const double Height = module.attr<double>(_Unicode(height), defHeight);
        const double Depth = module.attr<double>(_Unicode(depth), defDepth);
        const double BodyDepth = module.attr<double>(_Unicode(bodyDepth), defBodyDepth);
        const double CopperTick = module.attr<double>(_Unicode(copperThick), defCopperThick);

        Assembly modAss { std::format("GEMAssembly_{}", module.id()) };

        Box GBodyBox { Witdh * 0.5, Height * 0.5, BodyDepth * 0.5 };
        Volume GBodyVol { "GEMBodyVol", GBodyBox, theDetector.material("FR4") };
        modAss.placeVolume(GBodyVol, Position(0., 0., 0.5 * (BodyDepth - Depth)));

        Box ROBox { Witdh * 0.5, Height * 0.5, CopperTick * 0.5 };
        Volume ROVol { "GEMROVol", ROBox, theDetector.material("Copper") };
        auto roPlaced = modAss.placeVolume(ROVol, Position(0., 0., BodyDepth + 0.5 * (CopperTick - Depth)));
        roPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
        ROVol.setSensitiveDetector(sens_det);

        auto mpos = Position(PosX, PosY, PosZ);
        auto mrot = RotationZYX(RotZ, RotY, RotX);
        auto mod_transf = Transform3D(mrot, mpos);
        PlacedVolume modPlaced = envelope.placeVolume(modAss, mod_transf);
    }

    return subdet;
}

DECLARE_DETELEMENT(NA64GEM_base, create_element)
