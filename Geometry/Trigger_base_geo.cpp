#include "XML/Utilities.h"
#include "DD4hep/DetFactoryHelper.h"
#include "DDRec/DetectorData.h"

#include <format>

using namespace dd4hep;

static Ref_t create_element(Detector& theDetector, xml_h xml_ent, SensitiveDetector sens_det)
{
    xml_det_t x_det = xml_ent;
    sens_det.setType( "trigger" );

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
    	const double Radius = module.attr<double>(_Unicode(radius), 0.0);
    	const double Witdh = module.attr<double>(_Unicode(width), 0.0);
    	const double Height = module.attr<double>(_Unicode(height), 0.0);
    	const double Thick = module.attr<double>(_Unicode(thickness), 0.0);

    	const int profile = module.attr<int>(_Unicode(profile), 0);

    	auto mpos = Position(PosX, PosY, PosZ);
		auto mrot = RotationZYX(RotZ, RotY, RotX);
		auto mod_transf = Transform3D( mrot, mpos);

		if (profile == 0)
    	{
    		Tube trTube { 0.0, Radius, Thick * 0.5 };
    		Volume trVol { std::format("TriggerVol_{}", module.nameStr()), trTube,
    				       theDetector.material("Calo scintillator") };  // TODO check material
    		trVol.setSensitiveDetector(sens_det);

    		PlacedVolume modPlaced = envelope.placeVolume(trVol, mod_transf);
    		modPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
    	}
    	else if(profile == 1)
    	{
    		Box vBox { Witdh * 0.5, Height * 0.5, Thick * 0.5 };
    		Tube vHole { 0.0, Radius, Thick * 0.5 };
    		SubtractionSolid vDelta { vBox, vHole, Position(0.0, 0.0, 0.0) };
    		Volume trVol { std::format("TriggerVol_{}", module.nameStr()), vDelta,
    		    		   theDetector.material("Calo scintillator") };
    		trVol.setSensitiveDetector(sens_det);

    		PlacedVolume modPlaced = envelope.placeVolume(trVol, mod_transf);
    		modPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
    	}
    	else if(profile == 2)
    	{
    		Box vBox { Witdh * 0.5, Height * 0.5, Thick * 0.5 };
    		Volume trVol { std::format("TriggerVol_{}", module.nameStr()), vBox,
    		    		   theDetector.material("Calo scintillator") };
    		trVol.setSensitiveDetector(sens_det);

    		PlacedVolume modPlaced = envelope.placeVolume(trVol, mod_transf);
    		modPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
    	}
    }

    return subdet;
}

DECLARE_DETELEMENT(NA64Trigger_base, create_element)
