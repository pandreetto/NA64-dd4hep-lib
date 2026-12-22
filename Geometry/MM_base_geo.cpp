#include "XML/Utilities.h"
#include "DD4hep/DetFactoryHelper.h"
#include "DDRec/DetectorData.h"

#include <format>
#include <string>

using namespace dd4hep;
using std::string;

static Ref_t create_element(Detector& theDetector, xml_h xml_ent, SensitiveDetector sens_det)
{
    xml_det_t x_det = xml_ent;
    sens_det.setType( "micromegas" );

    const double defAbsRadius = theDetector.constant<double>("DefAbsRadius");
    const double defInRadius = theDetector.constant<double>("DefInnerRadius");
    const double defFilmThick = theDetector.constant<double>("DefFilmThickness");
    const double defGasLen = theDetector.constant<double>("DefGasLength");
    const double defMicroWidth = theDetector.constant<double>("DefMicroWidth");
    const double defMicroHeight = theDetector.constant<double>("DefMicroHeight");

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
    	const double Witdh = module.attr<double>(_Unicode(width), 0.0);
    	const double Height = module.attr<double>(_Unicode(height), 0.0);
    	const double Depth = module.attr<double>(_Unicode(depth), 0.0);
    	const double absRadius = module.attr<double>(_Unicode(absRadius), defAbsRadius);
    	const double inRadius = module.attr<double>(_Unicode(innerRadius), defInRadius);
    	const double microWidth = module.attr<double>(_Unicode(microWidth), defMicroWidth);
    	const double microHeight = module.attr<double>(_Unicode(microHeight), defMicroHeight);
    	const double filmThick = module.attr<double>(_Unicode(filmThickness), defFilmThick);
    	const double gasLength = module.attr<double>(_Unicode(gasLength), defGasLen);
    	const double activeWidth = module.attr<double>(_Unicode(activeWidth), 0.0);
    	const double activeHeight = module.attr<double>(_Unicode(activeHeight), 0.0);
    	const double activeRot = module.attr<double>(_Unicode(activeRotation), 0.0);
    	const double copperThick = module.attr<double>(_Unicode(copperThickness), 0.0);
    	const double roThick = module.attr<double>(_Unicode(readoutThickness), 0.0);
    	const double pcbThick = module.attr<double>(_Unicode(pcbThickness), 0.0);
    	const double plThick = module.attr<double>(_Unicode(plThickness), 0.0);
    	const double epoThick = module.attr<double>(_Unicode(epoxyThickness), 0.0);
    	const double hcombThick = module.attr<double>(_Unicode(hcombThickness), 0.0);
    	const double botThick = module.attr<double>(_Unicode(bottomThickness), 0.0);

    	const int pcbLayers = module.attr<int>(_Unicode(pcbLayers), 2);
    	const int profile = module.attr<int>(_Unicode(profile), 0);
        const string hCombMat = module.attr<string>(_Unicode(hcombMaterial), "Air");

    	Assembly modAss { std::format("MMAssembly_{}", module.id()) };

    	/* *********************************************************************
		 * Top of micromegas
		 * ********************************************************************* */
    	if (profile == 0)
    	{
        	Tube topTube { 0.0, absRadius, filmThick * 0.5 };
        	Volume topKapVol { "topKaptonVol", topTube, theDetector.material("Kapton") };
        	modAss.placeVolume(topKapVol, Position(0., 0., -0.5 * Depth + filmThick * 0.5));
        	Volume topMylVol { "topMylarVol", topTube, theDetector.material("Mylar") };
        	modAss.placeVolume(topMylVol, Position(0., 0., -0.5 * Depth + filmThick * 1.5));
    	}
    	else
    	{
    		Box topBox { activeWidth * 0.5, activeHeight * 0.5, filmThick * 0.5 };
        	Volume topKapVol { "topKaptonVol", topBox, theDetector.material("Kapton") };
        	modAss.placeVolume(topKapVol, Position(0., 0., -0.5 * Depth + filmThick * 0.5));
        	Volume topMylVol { "topMylarVol", topBox, theDetector.material("Mylar") };
        	modAss.placeVolume(topMylVol, Position(0., 0., -0.5 * Depth + filmThick * 1.5));
    	}

    	double zoffset = -0.5 * Depth + filmThick * 2.0;

    	/* *********************************************************************
		 * Gas and Micro
		 * ********************************************************************* */
    	auto pos1 = Position(0.0, 0.0, zoffset + gasLength * 0.5);
    	if (profile == 0)
    	{
        	Tube mbTube { inRadius, absRadius, gasLength * 0.5 };
        	Volume mbVol { "microVol", mbTube, theDetector.material("FR4") };
        	modAss.placeVolume(mbVol, pos1);

        	Tube gasTube { 0.0, inRadius, gasLength * 0.5 };
        	Volume gasVol { "gasVol", gasTube, theDetector.material("Argon") };
        	auto gasPlaced = modAss.placeVolume(gasVol, pos1);
        	gasPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
        	gasVol.setSensitiveDetector(sens_det);
    	}
    	else
    	{
    		Box gasBox { activeWidth * 0.5, activeHeight * 0.5, gasLength * 0.5 };
    		Box tmpBox { microWidth * 0.5, microHeight * 0.5, gasLength * 0.5 };
    		SubtractionSolid microBox { tmpBox, gasBox, Position(0.0, 0.0, 0.0) };
    		Volume mbVol { "microVol", microBox, theDetector.material("FR4") };
    		modAss.placeVolume(mbVol, pos1);

    		Volume gasVol { "gasVol", gasBox, theDetector.material("Argon") };
    		auto gasPlaced = modAss.placeVolume(gasVol, pos1);
			gasPlaced.addPhysVolID("system", x_det.id()).addPhysVolID("moduleid", module.id());
			gasVol.setSensitiveDetector(sens_det);
    	}

    	zoffset += gasLength;

    	Box copperBox { activeWidth * 0.5, activeHeight * 0.5, copperThick * 0.5 };
    	Volume copperVol { "copperVol", copperBox, theDetector.material("Copper") };
    	Box copROBox { activeWidth * 0.5, activeHeight * 0.5, roThick * 0.5 };
    	Volume copROVol { "copROVol", copROBox, theDetector.material("Copper") };
    	Box pcbBox { activeWidth * 0.5, activeHeight * 0.5, pcbThick * 0.5 };
    	Volume pcbVol { "pcbVol", pcbBox, theDetector.material("FR4") };
    	Box plBox { activeWidth * 0.5, activeHeight * 0.5, plThick * 0.5 };
    	Volume plVol { "plVol", plBox, theDetector.material("FR4") };

    	Box epoBox { Witdh * 0.5, Height * 0.5, epoThick * 0.5 };
    	Volume epoVol { "EpoxyVol", epoBox, theDetector.material("FR4") };
    	Box hcBox { Witdh * 0.5, Height * 0.5, hcombThick * 0.5 };
        Volume hcVol { "HoneycombVol", hcBox, theDetector.material(hCombMat) };
    	Box botBox { Witdh * 0.5, Height * 0.5, botThick * 0.5 };
    	Volume botVol { "BottomVol", botBox, theDetector.material("Copper") };

    	auto actRot = RotationZYX(activeRot, 0.0, 0.0);

    	for (int k = 0; k < pcbLayers; k++)
    	{
        	auto trans1 = Transform3D(actRot, Position(0.0, 0.0, zoffset + copperThick * 0.5));
        	modAss.placeVolume(copperVol, trans1);
        	zoffset += copperThick;

        	auto trans2 = Transform3D(actRot, Position(0.0, 0.0, zoffset + pcbThick * 0.5));
        	if (k == 0)
        	{
        		modAss.placeVolume(pcbVol, trans2);
        		zoffset += pcbThick;
        	}
        	else
        	{
        		modAss.placeVolume(plVol, trans2);
				zoffset += plThick;
        	}

        	auto trans3 = Transform3D(actRot, Position(0.0, 0.0, zoffset + roThick * 0.5));
        	modAss.placeVolume(copROVol, trans3);
    		zoffset += roThick;

        	if (k != (pcbLayers - 1))
        	{
				auto trans4 = Transform3D(actRot, Position(0.0, 0.0, zoffset + plThick * 0.5));
				modAss.placeVolume(plVol, trans4);
				zoffset += plThick;
        	}
    	}
    	modAss.placeVolume(epoVol, Position(0.0, 0.0, zoffset + epoThick * 0.5));
    	zoffset += epoThick;
    	modAss.placeVolume(hcVol, Position(0.0, 0.0, zoffset + hcombThick * 0.5));
    	zoffset += hcombThick;
    	modAss.placeVolume(epoVol, Position(0.0, 0.0, zoffset + epoThick * 0.5));
    	zoffset += epoThick;
    	modAss.placeVolume(botVol, Position(0.0, 0.0, zoffset + botThick * 0.5));

    	auto mpos = Position(PosX, PosY, PosZ);
		auto mrot = RotationZYX(RotZ, RotY, RotX);
		auto mod_transf = Transform3D( mrot, mpos);
		PlacedVolume modPlaced = envelope.placeVolume(modAss, mod_transf);
    }

    return subdet;
}

DECLARE_DETELEMENT(NA64MM_base, create_element)
