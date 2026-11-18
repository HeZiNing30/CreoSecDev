
/*
	Copyright (c) 2023 PTC Inc. and/or Its Subsidiary Companies. All Rights Reserved.
*/



/*---------------------- Pro/Toolkit Includes ------------------------*/
#include "ProToolkit.h"
#include "ProFeature.h"
#include "ProElemId.h"
#include "ProExtrude.h"
#include "ProModFeat.h"
#include "ProStdSection.h"
#include "ProElement.h"
#include "ProElempath.h"
#include "ProFeatType.h"
#include "ProFeatForm.h"
#include "ProSelection.h"
#include "ProSection.h"

#include "ProExtrude.h"
#include <ProUtil.h>
#include <ProMessage.h>
#include <cstdlib>
#include <ProSolid.h>

static ProFileName message_file;

#define C_LOG(a) printf ("Status for %s is = %d\n", a, status ); \
	ERROR_CHECK( a, "UgSktExtrusionCreate.c", status );

#define C_PRINT(a) printf ( "%s\n", a);

/*===============================================================*\
FUNCTION : UserSktExtrusionProtrusion
PURPOSE  : Demonstrates the creation of the extruded protrusion
		   base feature.
\*===============================================================*/
ProError UserSktExtrusionProtrusion()
{
	ProReference REPDEP_ref2;
	ProReference REPDEP_ref1;
	ProErrorlist            errors;
	ProMdl                  model;
	ProModelitem            model_item;
	ProSelection            model_sel;
	ProFeature              feature;
	ProFeatureCreateOptions* opts = 0;
	ProElempath             path;
	ProElempathItem         path_items[2];
	ProSection              section;
	ProAsmcomppath          comp_path;
	ProAsmcomppath* p_comp_path = NULL;
	ProValue                value;

	ProElement sketch_element;
	ProElement created_elemtree;

	ProElement pro_e_feature_tree;
	ProElement pro_e_feature_form;
	ProElement pro_e_ext_surf_cut_solid_type;
	ProElement pro_e_remove_material;
	ProElement pro_e_feat_form_is_thin;
	ProElement pro_e_std_direction;
	ProElement pro_e_std_matrlside;

	ProElement pro_e_std_ext_depth;
	ProElement pro_e_ext_depth_from;
	ProElement pro_e_ext_depth_from_type;
	ProElement pro_e_ext_depth_from_value;
	ProElement pro_e_ext_depth_to;
	ProElement pro_e_ext_depth_to_type;

	ProElement pro_e_std_section;
	ProElement pro_e_std_sec_method;
	ProElement pro_e_std_sec_setup_plane;
	ProElement pro_e_std_sec_plane;
	ProElement pro_e_std_sec_plane_view_dir;
	ProElement pro_e_std_sec_plane_orient_dir;
	ProElement pro_e_std_sec_plane_orient_ref;


	ProSelection* sketch_refs;
	ProError 	status;
	ProValueData 	value_data;
	ProSelection* p_select;
	int 		n_select;

	ProStringToWstring(message_file, (char*)"utilities.txt");

	auto log_file = PTApplsUnicodeFopen("ug_sketched_curve.log", "w");

	/*---------------------------------------------------------------*\
	  Populating root element PRO_E_FEATURE_TREE
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_FEATURE_TREE, &pro_e_feature_tree);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_FEATURE_FORM
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_FEATURE_FORM, &pro_e_feature_form);
	status = ProElementIntegerSet(pro_e_feature_form, PRO_EXTRUDE);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL, pro_e_feature_form);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_EXT_SURF_CUT_SOLID_TYPE
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_SURF_CUT_SOLID_TYPE, &pro_e_ext_surf_cut_solid_type);
	status = ProElementIntegerSet(pro_e_ext_surf_cut_solid_type, PRO_EXT_FEAT_TYPE_SOLID);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL, pro_e_ext_surf_cut_solid_type);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_REMOVE_MATERIAL
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_REMOVE_MATERIAL, &pro_e_remove_material);
	status = ProElementIntegerSet(pro_e_remove_material, PRO_EXT_MATERIAL_ADD);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL, pro_e_remove_material);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_FEAT_FORM_IS_THIN
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_FEAT_FORM_IS_THIN, &pro_e_feat_form_is_thin);
	status = ProElementIntegerSet(pro_e_feat_form_is_thin, PRO_EXT_FEAT_FORM_NO_THIN);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL, pro_e_feat_form_is_thin);


	/*---------------------------------------------------------------*\
	  Populating  compound element PRO_E_STD_EXT_DEPTH
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_STD_EXT_DEPTH, &pro_e_std_ext_depth);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL, pro_e_std_ext_depth);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_EXT_DEPTH
			  -> PRO_E_EXT_DEPTH_FROM
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM, &pro_e_ext_depth_from);
	status = ProElemtreeElementAdd(pro_e_std_ext_depth, NULL, pro_e_ext_depth_from);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_EXT_DEPTH
			  -> PRO_E_EXT_DEPTH_FROM
				 -> PRO_E_EXT_DEPTH_FROM_TYPE
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM_TYPE, &pro_e_ext_depth_from_type);
	status = ProElementIntegerSet(pro_e_ext_depth_from_type, PRO_EXT_DEPTH_FROM_BLIND);
	status = ProElemtreeElementAdd(pro_e_ext_depth_from, NULL, pro_e_ext_depth_from_type);

	/*---------------------------------------------------------------*\
	 Populating  element PRO_E_STD_EXT_DEPTH
			 -> PRO_E_EXT_DEPTH_FROM
				-> PRO_E_EXT_DEPTH_FROM_VALUE
   \*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM_VALUE, &pro_e_ext_depth_from_value);
	status = ProElementDecimalsSet(pro_e_ext_depth_from_value, 4);
	status = ProElementDoubleSet(pro_e_ext_depth_from_value, 120.000000);
	status = ProElemtreeElementAdd(pro_e_ext_depth_from, NULL, pro_e_ext_depth_from_value);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_EXT_DEPTH
			  -> PRO_E_EXT_DEPTH_TO
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO, &pro_e_ext_depth_to);
	status = ProElemtreeElementAdd(pro_e_std_ext_depth, NULL, pro_e_ext_depth_to);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_EXT_DEPTH
			  -> PRO_E_EXT_DEPTH_TO
				 -> PRO_E_EXT_DEPTH_TO_TYPE
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO_TYPE, &pro_e_ext_depth_to_type);
	status = ProElementIntegerSet(pro_e_ext_depth_to_type, PRO_EXT_DEPTH_SYMMETRIC);
	status = ProElemtreeElementAdd(pro_e_ext_depth_to, NULL, pro_e_ext_depth_to_type);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_SECTION
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_STD_SECTION, &pro_e_std_section);
	status = ProElemtreeElementAdd(pro_e_feature_tree, NULL,
		pro_e_std_section);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_STD_SECTION
			  -> PRO_E_STD_SEC_SETUP_PLANE
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_STD_SEC_SETUP_PLANE,
		&pro_e_std_sec_setup_plane);
	status = ProElemtreeElementAdd(pro_e_std_section, NULL,
		pro_e_std_sec_setup_plane);

	sketch_refs = (ProSelection*)calloc(2, sizeof(ProSelection));

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_STD_SECTION
			  -> PRO_E_STD_SEC_SETUP_PLANE
				 -> PRO_E_STD_SEC_PLANE
	\*---------------------------------------------------------------*/
	status = ProMessageDisplay(message_file, (char*)"Select Surface for sketch placement");
	printf("Please select datum,surface,sldface,qltface_ID_5 type of Modelitem\n");
	status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL, NULL,
		NULL, NULL, &p_select, &n_select);
	if (n_select <= 0) return -1;
	else
	{
		status = ProSelectionCopy(p_select[0], &sketch_refs[0]);
	}
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE, &pro_e_std_sec_plane);
	status = ProSelectionToReference(p_select[0], &REPDEP_ref1);
	status = ProElementReferenceSet(pro_e_std_sec_plane, REPDEP_ref1);
	status = ProElemtreeElementAdd(pro_e_std_sec_setup_plane, NULL,
		pro_e_std_sec_plane);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_STD_SECTION
			  -> PRO_E_STD_SEC_SETUP_PLANE
				 -> PRO_E_STD_SEC_PLANE_VIEW_DIR
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_VIEW_DIR,
		&pro_e_std_sec_plane_view_dir);
	status = ProElementIntegerSet(pro_e_std_sec_plane_view_dir, PRO_SEC_VIEW_DIR_SIDE_ONE);
	status = ProElemtreeElementAdd(pro_e_std_sec_setup_plane, NULL,
		pro_e_std_sec_plane_view_dir);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_STD_SECTION
			  -> PRO_E_STD_SEC_SETUP_PLANE
				 -> PRO_E_STD_SEC_PLANE_ORIENT_DIR
	\*---------------------------------------------------------------*/
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_DIR,
		&pro_e_std_sec_plane_orient_dir);
	status = ProElementIntegerSet(pro_e_std_sec_plane_orient_dir, PRO_SEC_ORIENT_DIR_UP);
	status = ProElemtreeElementAdd(pro_e_std_sec_setup_plane, NULL,
		pro_e_std_sec_plane_orient_dir);

	/*---------------------------------------------------------------*\
	  Populating element PRO_E_STD_SECTION
			  -> PRO_E_STD_SEC_SETUP_PLANE
				 -> PRO_E_STD_SEC_PLANE_ORIENT_REF
	\*---------------------------------------------------------------*/
	status = ProMessageDisplay(message_file,
		(char*)"Select Surface for sketch orientation");
	printf("Select datum,surface,sldface,qltface_ID_5 type of Modelitem\n");
	status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL,
		NULL, NULL, NULL, &p_select, &n_select);
	if (n_select <= 0) return -1;
	else
	{
		status = ProSelectionCopy(p_select[0], &sketch_refs[1]);
	}

	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_REF,
		&pro_e_std_sec_plane_orient_ref);
	status = ProSelectionToReference(p_select[0], &REPDEP_ref2);
	status = ProElementReferenceSet(pro_e_std_sec_plane_orient_ref, REPDEP_ref2);
	status = ProElemtreeElementAdd(pro_e_std_sec_setup_plane, NULL,
		pro_e_std_sec_plane_orient_ref);

	/*---------------------------------------------------------------*\
	  Creating incomplete feature in the current model.
	\*---------------------------------------------------------------*/
	status = ProMdlCurrentGet(&model);
	if (status != PRO_TK_NO_ERROR) return (status);
	status = ProMdlToModelitem(model, &model_item);
	status = ProSelectionAlloc(p_comp_path, &model_item,
		&model_sel);


	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions),
		1, (ProArray*)&opts);

	opts[0] = PRO_FEAT_CR_INCOMPLETE_FEAT;

	status = ProFeatureWithoptionsCreate(model_sel, pro_e_feature_tree,
		opts, PRO_REGEN_NO_FLAGS, &feature, &errors);

	status = ProArrayFree((ProArray*)&opts);

	/* Using the element tree from created feature */
	status = ProFeatureElemtreeExtract(&feature, NULL, PRO_FEAT_EXTRACT_NO_OPTS,
		&created_elemtree);

	/*---------------------------------------------------------------*\
	  Getting the initialized section element from the database.
	\*---------------------------------------------------------------*/
	/* path to PRO_E_SKETCHER element */
	path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_items[0].path_item.elem_id = PRO_E_STD_SECTION;
	path_items[1].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_items[1].path_item.elem_id = PRO_E_SKETCHER;
	status = ProElempathAlloc(&path);
	status = ProElempathDataSet(path, path_items, 2);

	status = ProElemtreeElementGet(created_elemtree, path, &sketch_element);

	status = ProElementSpecialvalueGet(sketch_element, NULL, (void*)&section);

	/*---------------------------------------------------------------*\
	   Creating a 3-D section
	\*---------------------------------------------------------------*/

	status = UserSectionBuild((ProSection)section,
		sketch_refs);

	ProElempathFree(&path);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_MATRLSIDE (must be done once section is set)
	\*---------------------------------------------------------------*/
	path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_items[0].path_item.elem_id = PRO_E_STD_MATRLSIDE;

	status = ProElempathAlloc(&path);
	status = ProElempathDataSet(path, path_items, 1);

	status = ProElemtreeElementGet(created_elemtree, path, &pro_e_std_matrlside);

	status = ProElementIntegerSet(pro_e_std_matrlside, PRO_EXT_MATERIAL_SIDE_ONE);

	ProElempathFree(&path);

	/*---------------------------------------------------------------*\
	  Populating  element PRO_E_STD_DIRECTION (must be done once section is set)
	\*---------------------------------------------------------------*/
	path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_items[0].path_item.elem_id = PRO_E_STD_DIRECTION;

	status = ProElempathAlloc(&path);
	status = ProElempathDataSet(path, path_items, 1);

	status = ProElemtreeElementGet(created_elemtree, path, &pro_e_std_direction);

	status = ProElementIntegerSet(pro_e_std_direction, PRO_EXT_CR_IN_SIDE_TWO);

	ProElempathFree(&path);

	/*---------------------------------------------------------------*\
	   Redefining the feature to make it complete.
	\*---------------------------------------------------------------*/

	status = ProSelectionAsmcomppathGet(model_sel, &comp_path);

	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions),
		1, (ProArray*)&opts);

	opts[0] = PRO_FEAT_CR_DEFINE_MISS_ELEMS;

	status = ProFeatureWithoptionsRedefine(&comp_path, &feature, created_elemtree,
		opts, PRO_REGEN_NO_FLAGS, &errors);

	status = ProArrayFree((ProArray*)&opts);

	/*---------------------------------------------------------------*\
		Free up the allocated memory.
	\*---------------------------------------------------------------*/
	status = ProFeatureElemtreeFree(&feature, created_elemtree);

	status = ProElementFree(&pro_e_feature_tree);

	free(sketch_refs);

	return (status);
}

#undef C_LOG
#undef C_PRINT