#include "main.h"

#include <ProAsmcomp.h>
#include <ProFeature.h>
#include <ProMdl.h>
#include <ProMessage.h>
#include <ProPattern.h>
#include <vector>

class ModifyAssemblyDistance
{
public:

	void ComponentFeatVisitAction();
	void GetAssemblyModel();
	void ChangeSolidSize();
	void ModifyFeature();
	void CreateUserSection();
	ProError SketchedCurveCreate();
};
