#include "pch.h"
#include "framework.h"
#include "practice0711.h"
#include "CreateFeature.h"

#include "ProToolkit.h"       // Pro/Toolkit核心头文件（基础函数、错误码等）
#include "ProFeature.h"       // 特征相关函数/结构体（特征创建、重定义等）
#include "ProElemId.h"        // 元素ID定义（如PRO_E_FEATURE_TREE）
#include "ProExtrude.h"       // 拉伸特征专用函数/枚举（如PRO_EXTRUDE）
#include "ProModFeat.h"       // 模型特征相关
#include "ProStdSection.h"    // 标准截面相关
#include "ProElement.h"       // 元素树（Element Tree）核心函数
#include "ProElempath.h"      // 元素路径（定位元素树中的特定元素）
#include "ProFeatType.h"      // 特征类型枚举（如PRO_FEAT_FIRST_FEAT）
#include "ProFeatForm.h"      // 特征形式枚举（如PRO_EXTRUDE）
#include "ProSelection.h"     // 选择集相关（模型选择、特征选择）
#include "ProSection.h"       // 截面相关函数（创建2D截面、添加图元等）

#include "ProExtrude.h"       // 重复引入（可删除，属于冗余）

ProFileName MsgFile;

#pragma region 函数声明
ProError UserSectionFirstFeatureBuild(ProSection* section);
#pragma endregion


ProError CreateFeature::CreateRectFeature()
{
	ProErrorlist error;
	ProMdl model;
	ProModelitem model_item;
	ProSelection model_sec;               // 选择集（选中当前模型）
	ProFeature feature;                   // 要创建的拉伸特征对象
	ProFeatureCreateOptions* opts = 0;    // 特征创建选项（如创建不完整特征）
	ProElempath path;                     // 元素路径（定位元素树中的PRO_E_SKETCHER）
	ProElempathItem path_item[2];
	ProSection section = NULL;                   // 2D截面对象
	ProAsmcomppath comp_path;             // 组件路径（用于特征重定义）
	ProAsmcomppath* p_comp_path = NULL;
	ProValue val;
	ProValue new_val;

	ProElement e_section;        //标准截面节点
	ProReference ref1;                 //草绘放置参考平面
	ProReference ref2;                 //草绘定向参考平面
	ProElement e_sec_plane_view_dir;//视图方向节点
	ProElement e_sec_plane_ori_dir; //定向方向节点
	ProElement e_sec_plane_ori_ref; //定向参考节点
	ProElement e_sec_setup_plane;//截面放置平面父节点
	ProElement e_sec_plane;      //截面放置平面节点
	// 选择集
	ProSelection* sketch_refs;

	//元素树节点
	ProElement sketch_element;
	ProElement created_elemtree;
	ProElement e_feature_tree;
	ProElement e_feature_type;
	ProElement e_feature_form;
	ProElement e_feat_form_is_thin;
	ProElement e_thickness;
	ProElement e_depth;
	ProElement e_depth_from;
	ProElement e_depth_from_type;
	ProElement e_depth_from_value;
	ProElement e_depth_to;
	ProElement e_depth_to_type;
	ProElement e_depth_to_value;
	ProElement sketcher;

	ProError status;
	ProValueData val_data;
	ProSelection* p_select;
	int n_select;

	ProStringToWstring(MsgFile, (char*)"msg.txt");

	status = ProElementAlloc(PRO_E_FEATURE_TREE, &e_feature_tree);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_FEATURE_TYPE, &e_feature_type);
	status = ProElementIntegerSet(e_feature_type, PRO_FEAT_FIRST_FEAT);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_feature_type);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_FEATURE_FORM, &e_feature_form);
	status = ProElementIntegerSet(e_feature_form, PRO_EXTRUDE);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_feature_form);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_STD_EXT_DEPTH, &e_depth);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_depth);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM, &e_depth_from);
	status = ProElemtreeElementAdd(e_depth, NULL, e_depth_from);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM_TYPE, &e_depth_from_type);
	status = ProElementIntegerSet(e_depth_from_type, PRO_EXT_DEPTH_FROM_BLIND);
	status = ProElemtreeElementAdd(e_depth_from, NULL, e_depth_from_type);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM_VALUE, &e_depth_from_value);
	status = ProElementIntegerSet(e_depth_from_value, 4);
	status = ProElementDoubleSet(e_depth_from_value, 120.000000);
	status = ProElemtreeElementAdd(e_depth_from, NULL, e_depth_from_value);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO, &e_depth_to);
	status = ProElemtreeElementAdd(e_depth, NULL, e_depth_to);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO_TYPE, &e_depth_to_type);
	status = ProElementIntegerSet(e_depth_to_type, PRO_EXT_DEPTH_TO_BLIND);
	status = ProElemtreeElementAdd(e_depth_to, NULL, e_depth_to_type);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO_VALUE, &e_depth_to_value);
	status = ProElementDecimalsSet(e_depth_to_value, 4);
	status = ProElementDoubleSet(e_depth_to_value, 0.0);
	status = ProElemtreeElementAdd(e_depth_to, NULL, e_depth_to_value);
	if (status != PRO_TK_NO_ERROR) return status;


	// 添加标准截面元素
	status = ProElementAlloc(PRO_E_STD_SECTION, &e_section);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_section);
	// 添加截面放置平面父节点
	status = ProElementAlloc(PRO_E_STD_SEC_SETUP_PLANE, &e_sec_setup_plane);
	status = ProElemtreeElementAdd(e_section, NULL, e_sec_setup_plane);
	// 分配草绘参考数组
	sketch_refs = (ProSelection*)calloc(2, sizeof(ProSelection));
	// 添加截面放置平面+用户选择平面
	//选择草绘放置平面
	status = ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "Select Surface for sketch orientation");
	status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL, NULL, NULL, NULL, &p_select, &n_select);
	if (n_select <= 0) return PRO_TK_ABORT;
	else
	{
		status = ProSelectionCopy(p_select[0], &sketch_refs[0]);
	}
	// 分配放置平面元素
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE, &e_sec_plane);
	// 将选择集转为参考对象
	status = ProSelectionToReference(p_select[0], &ref1);
	// 设置放置平面元素的参考值
	status = ProElementReferenceSet(e_sec_plane, ref1);
	// 挂载到放置平面父节点下
	status = ProElemtreeElementAdd(e_sec_setup_plane, NULL, e_sec_plane);

	// 添加视图方向元素
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_VIEW_DIR, &e_sec_plane_view_dir);
	status = ProElementIntegerSet(e_sec_plane_view_dir, PRO_SEC_VIEW_DIR_SIDE_ONE); //默认正向
	status = ProElemtreeElementAdd(e_sec_setup_plane, NULL, e_sec_plane_view_dir);
	// 添加定向方向元素
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_DIR, &e_sec_plane_ori_dir);
	status = ProElementIntegerSet(e_sec_plane_ori_dir, PRO_SEC_ORIENT_DIR_UP);
	status = ProElemtreeElementAdd(e_sec_setup_plane, NULL, e_sec_plane_ori_dir);
	// 添加定向参考节点+用户选择平面
	status = ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "Select Surface for sketch orientation");
	status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL, NULL, NULL, NULL, &p_select, &n_select);
	if (n_select <= 0) return PRO_TK_ABORT;
	else
	{
		status = ProSelectionCopy(p_select[0], &sketch_refs[1]); //注意不一样
	}
	// 分配定向参考元素
	status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_REF, &e_sec_plane_ori_ref);
	// 将选择集转为参考对象
	status = ProSelectionToReference(p_select[0], &ref2);
	// 设置放置平面元素的参考值
	status = ProElementReferenceSet(e_sec_plane_ori_ref, ref2);
	// 挂载到放置平面父节点下
	status = ProElemtreeElementAdd(e_sec_setup_plane, NULL, e_sec_plane_ori_ref);

	status = ProMdlCurrentGet(&model);
	if (status != PRO_TK_NO_ERROR) return status;
	status = ProMdlToModelitem(model, &model_item);

	status = ProSelectionAlloc(p_comp_path, &model_item, &model_sec);

	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions), 1, (ProArray*) & opts);
	opts[0] = PRO_FEAT_CR_INCOMPLETE_FEAT;

	status = ProFeatureWithoptionsCreate(model_sec, e_feature_tree, opts, PRO_REGEN_NO_FLAGS, &feature, &error);
	status = ProArrayFree((ProArray*) & opts);

	status = ProFeatureElemtreeExtract(&feature, NULL, PRO_FEAT_EXTRACT_NO_OPTS, &created_elemtree);

	path_item[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_item[0].path_item.elem_id = PRO_E_STD_SECTION; //标准截面
	path_item[1].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_item[1].path_item.elem_id = PRO_E_SKETCHER;  //草绘器,本来是0

	status = ProElempathAlloc(&path);
	status = ProElempathDataSet(path, path_item, 2);

	// 通过路径获取草图截面元素
	status = ProElemtreeElementGet(created_elemtree, path, &sketch_element);

	// 从草图元素中获取截面对象（初始为空，后续填充）
	status = ProElementSpecialvalueGet(sketch_element, NULL, (ProAppData*) & section);

	// 自定义
	status = UserSectionFirstFeatureBuild(&section);//PRO_TK_EMPTY
	//// 补充：将选择的参考投影到截面
	//if (sketch_refs != NULL && section != NULL) {
	//	int entity_id;
	//	// 投影第一个参考（放置平面）
	//	status = ProSectionEntityFromProjection(section, sketch_refs[0], &entity_id);
	//	// 投影第二个参考（定向平面）
	//	status = ProSectionEntityFromProjection(section, sketch_refs[1], &entity_id);
	//}

	// 将构建好的截面赋值给草图元素
	status = ProElementSpecialvalueSet(sketch_element, section);//-1
	ProElempathFree(&path);

	status = ProSelectionAsmcomppathGet(model_sec, &comp_path);
	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions), 1, (ProArray*) & opts);
	opts[0] = PRO_FEAT_CR_DEFINE_MISS_ELEMS;
	status = ProFeatureWithoptionsRedefine(&comp_path, &feature, created_elemtree, opts, PRO_REGEN_NO_FLAGS, &error);
	status = ProArrayFree((ProArray*) & opts);

	status = ProFeatureElemtreeFree(&feature, created_elemtree);
	status = ProElementFree(&e_feature_tree);
	free(sketch_refs);      // 释放草绘参考数组

	return (status);
}

ProError UserSectionFirstFeatureBuild(ProSection* section)
{
	ProName wname;
	Pro2dLinedef line;       // 2D直线定义
	ProError status = PRO_TK_NO_ERROR;
	int line_id[4];          // 存储4条直线的ID（用于标识截面图元）;

	ProName section_name;

	// 错误消息
	ProWSecerror section_errors1;
	ProWSecerror section_errors2;
	ProWSecerror section_errors3;
	int n_sec;
	ProMsg error_message;
	char error_message_s[100];

	int i, error_id;

	status = ProSecerrorAlloc(&section_errors1);
	status = ProSecerrorAlloc(&section_errors2);
	status = ProSecerrorAlloc(&section_errors3);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProSection2DAlloc(section);
	if (status != PRO_TK_NO_ERROR) return status;

	//设置截面名称元素
	ProStringToWstring(wname, (char*)"name");
	status = ProSectionNameSet(*section, wname);

	status = ProSectionEpsilonSet(*section, 0.0001);
	if (status != PRO_TK_NO_ERROR) return status;

	line.type = PRO_2D_LINE;
	line.end1[0] = 0;
	line.end1[1] = 0;
	line.end2[0] = 100;
	line.end2[1] = 0;
	status = ProSectionEntityAdd(*section, (Pro2dEntdef*) & line, &line_id[0]);
	if (status != PRO_TK_NO_ERROR) return status;

	line.type = PRO_2D_LINE;
	line.end1[0] = 100;
	line.end1[1] = 0;
	line.end2[0] = 100;
	line.end2[1] = 100;
	status = ProSectionEntityAdd(*section, (Pro2dEntdef*)&line, &line_id[1]);
	if (status != PRO_TK_NO_ERROR) return status;

	line.type = PRO_2D_LINE;
	line.end1[0] = 100;
	line.end1[1] = 100;
	line.end2[0] = 0;
	line.end2[1] = 100;
	status = ProSectionEntityAdd(*section, (Pro2dEntdef*)&line, &line_id[2]);
	if (status != PRO_TK_NO_ERROR) return status;

	line.type = PRO_2D_LINE;
	line.end1[0] = 0;
	line.end1[1] = 100;
	line.end2[0] = 0;
	line.end2[1] = 0;
	status = ProSectionEntityAdd(*section, (Pro2dEntdef*)&line, &line_id[3]);
	if (status != PRO_TK_NO_ERROR) return status;

	status = ProSectionAutodim(*section, &section_errors1);

	if (status != PRO_TK_NO_ERROR)
	{
		status = ProSecerrorCount(&section_errors1, &n_sec);
		for (i = 0; i < n_sec; i++)
		{
			status = ProSecerrorMsgGet(section_errors1, i, error_message);
			ProWstringToString(error_message_s, error_message);
			status = ProSecerrorItemGet(section_errors1, i, &error_id);
		}
	}

	//status = ProSectionSolve(*section, &section_errors3);
	status = ProSectionRegenerate(*section, &section_errors3);

	if (status != PRO_TK_NO_ERROR)
	{
		status = ProSecerrorCount(&section_errors3, &n_sec);
	}
	//status = ProMdlSave(section);
	//ProMacro wmacro;
	//char* macro = (char*)"#MODE;#SKETCHER;#SEARCH/RETR;#IN SESSION;#TEST.SEC;";
	//ProStringToWstring(wmacro, macro);
	//status = ProMacroLoad(wmacro);

	//status = ProSecerrorFree(&section_errors1);
	//status = ProSecerrorFree(&section_errors2);
	//status = ProSecerrorFree(&section_errors3);
	return PRO_TK_NO_ERROR;
}



ProError ProElementSelectionSet(ProElement elem, ProSelection sel)
{
	ProArray refArr = NULL;
	ProReference ref;
	ProError status;

	ProValue val = NULL;
	ProValueData val_data;

	// 分配ProValue
	status = ProValueAlloc(&val);
	if (status != PRO_TK_NO_ERROR)
		return status;

	// -------------------- 参照TestSelect.c UtilSelectionFromXxx写法 --------------------
	val_data.type = PRO_VALUE_TYPE_SELECTION;
	val_data.v.r = sel;

	status = ProValueDataSet(val, &val_data);
	if (status != PRO_TK_NO_ERROR)
	{
		ProValueFree(val);
		return status;
	}

	status = ProElementValueSet(
		elem,
		val
	);

	if (status != PRO_TK_NO_ERROR)
	{
		ProValueFree(val);
		return status;
	}
	return status;
}

ProError ProElementFeatureSet(
	ProElement elem,
	const ProFeature* feat,
	ProSelection* outSelection
)
{
	if (elem == NULL ||
		feat == NULL ||
		outSelection == NULL ||
		feat->owner == NULL ||
		feat->id < 0 ||
		feat->type != PRO_FEATURE)
	{
		return PRO_TK_BAD_INPUTS;
	}

	*outSelection = NULL;

	ProError status = PRO_TK_NO_ERROR;
	ProModelitem featureItem;

	status = ProModelitemInit(
		feat->owner,
		feat->id,          // 正确：Feature ID
		PRO_FEATURE,       // 正确：对象类型
		&featureItem
	);
	if (status != PRO_TK_NO_ERROR)
		return status;

	// 参考TestSelect.c里面 UtilSelectionFromSurfaceId 实现逻辑
	status = ProSelectionAlloc(
		NULL,
		&featureItem,
		outSelection
	);
	if (status != PRO_TK_NO_ERROR)
		return status;

	status = ProSelectionVerify(*outSelection);

	if (status != PRO_TK_NO_ERROR)
	{
		ProSelectionFree(outSelection);
		*outSelection = NULL;
		return status;
	}

	status = ProElementSelectionSet(
		elem,
		*outSelection
	);

	if (status != PRO_TK_NO_ERROR)
	{
		ProSelectionFree(outSelection);
		*outSelection = NULL;
	}
}
/* ================================================================
 * 选择模型树中的已有 Sketch Feature
 * ================================================================ */
ProError PickOneSketchFeature(
	ProMdl model,
	ProFeature* outFeat)
{
	if (model == NULL || outFeat == NULL)
		return PRO_TK_BAD_INPUTS;

	ProError status = PRO_TK_NO_ERROR;

	ProSelection* selections = NULL;
	ProSelection selectedCopy = NULL;

	int selectionCount = 0;

	ProModelitem selectedItem;
	ProFeature selectedFeature;
	ProFeattype featureType;

	status = ProSelect(
		(char*)"feature",
		1,
		NULL,
		NULL,
		NULL,
		NULL,
		&selections,
		&selectionCount
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	if (selections == NULL || selectionCount != 1)
	{
		status = PRO_TK_BAD_INPUTS;
		goto cleanup;
	}

	/*
	 * 先复制选择结果，避免直接依赖 ProSelect 返回数组。
	 */
	status = ProSelectionCopy(
		selections[0],
		&selectedCopy
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProSelectionVerify(selectedCopy);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProSelectionModelitemGet(
		selectedCopy,
		&selectedItem
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	if (selectedItem.type != PRO_FEATURE)
	{
		status = PRO_TK_INVALID_TYPE;
		goto cleanup;
	}

	/*
	 * 使用 ProModelitemInit，避免手动假设结构布局。
	 */
	status = ProModelitemInit(
		selectedItem.owner,
		selectedItem.id,
		PRO_FEATURE,
		reinterpret_cast<ProModelitem*>(&selectedFeature)
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProFeatureTypeGet(
		&selectedFeature,
		&featureType
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
	 * 已有 Sketch Feature 一般是 sketched datum curve。
	 */
	if (featureType != PRO_FEAT_CURVE)
	{
		status = PRO_TK_INVALID_TYPE;
		goto cleanup;
	}

	*outFeat = selectedFeature;
	status = PRO_TK_NO_ERROR;

cleanup:

	if (selectedCopy != NULL)
	{
		ProSelectionFree(&selectedCopy);
		selectedCopy = NULL;
	}

	/*
	 * 正常情况下这里应释放 ProSelect 返回的数组。
	 *
	 * 如果你的环境仍然在 ProSelectionarrayFree() 中崩溃，
	 * 先注释这一段，并检查 Creo 12.4 include/lib/runtime 是否一致。
	 */
	//if (selections != NULL)
	//{
	//	ProSelectionarrayFree(selections);
	//	selections = NULL;
	//}

	return status;
}


/**
 * @brief 使用已存在草图，创建单侧盲深拉伸加材料 Protrusion
 * @param model 当前零件Mdl
 * @param sketchFeat 已存在2D草图(Datum Curve)特征句柄
 * @param sketchPlaneSel 草绘放置平面选择集(基准平面/实体面)
 * @param depth 盲拉伸深度 double
 * @param outNewFeat 返回新建拉伸特征
 * @return ProError
 */
ProError ExtrudeUseExistSketch(
	ProMdl model,
	ProFeature sketchFeat,
	double depth,
	ProFeature* outNewFeat)
{
	if (model == NULL ||
		outNewFeat == NULL ||
		sketchFeat.owner == NULL ||
		sketchFeat.id < 0 ||
		sketchFeat.type != PRO_FEATURE ||
		depth <= 0.0)
	{
		return PRO_TK_BAD_INPUTS;
	}
	ProError status = PRO_TK_NO_ERROR;

	ProModelitem modelItem;

	ProSelection modelSelection = NULL;
	ProSelection sketchSelection = NULL;

	ProElement rootTree = NULL;

	ProElement elemFeatureForm = NULL;
	ProElement elemSolidType = NULL;
	ProElement elemRemoveMaterial = NULL;

	ProElement elemStdSection = NULL;
	ProElement elemUseSketch = NULL;

	ProElement elemDirection = NULL;

	ProElement elemExtDepth = NULL;
	ProElement elemDepthTo = NULL;
	ProElement elemDepthToType = NULL;
	ProElement elemDepthToValue = NULL;

	ProFeatureCreateOptions* options = NULL;

	ProError modelVerify = PRO_TK_GENERAL_ERROR;
	ProError sketchVerify = PRO_TK_GENERAL_ERROR;

	ProFeature new_extrude;
	new_extrude.owner = NULL;
	new_extrude.id = -1;
	new_extrude.type = PRO_TYPE_UNUSED;

	ProErrorlist errList;
	errList.error_number = 0;
	errList.error_list = NULL;

	/*
  * ------------------------------------------------------------
  * 1. 创建目标模型 Selection
  * ------------------------------------------------------------
  */
	status = ProMdlToModelitem(
		model,
		&modelItem
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProSelectionAlloc(
		NULL,
		&modelItem,
		&modelSelection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	modelVerify = ProSelectionVerify(modelSelection);

	if (modelVerify != PRO_TK_NO_ERROR)
	{
		status = modelVerify;
		goto cleanup;
	}

	/*
 * ------------------------------------------------------------
 * 2. 创建 Feature Tree 根节点
 *
 * 这一段不能注释，否则 rootTree 一直是 NULL。
 * ------------------------------------------------------------
 */
	status = ProElementAlloc(
		PRO_E_FEATURE_TREE,
		&rootTree
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
  * ------------------------------------------------------------
  * 3. Feature Form = Extrude
  * ------------------------------------------------------------
  */
	status = ProElementAlloc(
		PRO_E_FEATURE_FORM,
		&elemFeatureForm
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElementIntegerSet(
		elemFeatureForm,
		PRO_EXTRUDE
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemFeatureForm
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
  * ------------------------------------------------------------
  * 4. 创建实体 Extrude
  * ------------------------------------------------------------
  */
	status = ProElementAlloc(
		PRO_E_EXT_SURF_CUT_SOLID_TYPE,
		&elemSolidType
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElementIntegerSet(
		elemSolidType,
		PRO_EXT_FEAT_TYPE_SOLID
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemSolidType
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;
	/*
 * ------------------------------------------------------------
 * 5. 加材料
 * ------------------------------------------------------------
 */
	status = ProElementAlloc(
		PRO_E_REMOVE_MATERIAL,
		&elemRemoveMaterial
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElementIntegerSet(
		elemRemoveMaterial,
		PRO_EXT_MATERIAL_ADD
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemRemoveMaterial
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
  * ------------------------------------------------------------
  * 6. 创建标准 Section
  * ------------------------------------------------------------
  */
	status = ProElementAlloc(
		PRO_E_STD_SECTION,
		&elemStdSection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemStdSection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
  * ------------------------------------------------------------
  * 7. 使用已有 Sketch Feature
  *
  * PRO_E_SEC_USE_SKETCH 是 Selection 类型。
  * ------------------------------------------------------------
  */
	status = ProElementAlloc(
		PRO_E_SEC_USE_SKETCH,
		&elemUseSketch
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElementFeatureSet(
		elemUseSketch,
		&sketchFeat,
		&sketchSelection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	sketchVerify = ProSelectionVerify(sketchSelection);

	if (sketchVerify != PRO_TK_NO_ERROR)
	{
		status = sketchVerify;
		goto cleanup;
	}

	status = ProElemtreeElementAdd(
		elemStdSection,
		NULL,
		elemUseSketch
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
  * ------------------------------------------------------------
  * 8. 拉伸方向 = Side One
  * ------------------------------------------------------------
  */
	status = ProElementAlloc(
		PRO_E_STD_DIRECTION,
		&elemDirection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElementIntegerSet(
		elemDirection,
		PRO_EXT_CR_IN_SIDE_TWO
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemDirection
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
	 * ------------------------------------------------------------
	 * 9. 标准拉伸深度
	 * ------------------------------------------------------------
	 */
	status = ProElementAlloc(
		PRO_E_STD_EXT_DEPTH,
		&elemExtDepth
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		rootTree,
		NULL,
		elemExtDepth
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	/*
 * ------------------------------------------------------------
 * 10. Side One 深度
 * ------------------------------------------------------------
 */
	status = ProElementAlloc(
		PRO_E_EXT_DEPTH_TO,
		&elemDepthTo
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

	status = ProElemtreeElementAdd(
		elemExtDepth,
		NULL,
		elemDepthTo
	);

	if (status != PRO_TK_NO_ERROR)
		goto cleanup;

		/*
		 * ------------------------------------------------------------
		 * 11. 深度类型 = Blind
		 * ------------------------------------------------------------
		 */
		status = ProElementAlloc(
			PRO_E_EXT_DEPTH_TO_TYPE,
			&elemDepthToType
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		status = ProElementIntegerSet(
			elemDepthToType,
			PRO_EXT_DEPTH_TO_BLIND
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		status = ProElemtreeElementAdd(
			elemDepthTo,
			NULL,
			elemDepthToType
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		/*
		 * ------------------------------------------------------------
		 * 12. Blind 深度值
		 * ------------------------------------------------------------
		 */
		status = ProElementAlloc(
			PRO_E_EXT_DEPTH_TO_VALUE,
			&elemDepthToValue
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		status = ProElementDoubleSet(
			elemDepthToValue,
			depth
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		status = ProElemtreeElementAdd(
			elemDepthTo,
			NULL,
			elemDepthToValue
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		/*
 * ------------------------------------------------------------
 * 13. 创建 Options ProArray
 * ------------------------------------------------------------
 */
		status = ProArrayAlloc(
			1,
			sizeof(ProFeatureCreateOptions),
			1,
			reinterpret_cast<ProArray*>(&options)
		);

		if (status != PRO_TK_NO_ERROR)
			goto cleanup;

		options[0] = PRO_FEAT_CR_NO_OPTS;

		/*
		  * ------------------------------------------------------------
		  * 14. 最终验证
		  * ------------------------------------------------------------
		  */
		modelVerify = ProSelectionVerify(modelSelection);

		if (modelVerify != PRO_TK_NO_ERROR)
		{
			status = modelVerify;
			goto cleanup;
		}

		sketchVerify = ProSelectionVerify(sketchSelection);

		if (sketchVerify != PRO_TK_NO_ERROR)
		{
			status = sketchVerify;
			goto cleanup;
		}

	/*
	 * ------------------------------------------------------------
	 * 15. 创建新 Feature
	 * ------------------------------------------------------------
	 */
	status = ProFeatureWithoptionsCreate(
		modelSelection,
		rootTree,
		options,
		PRO_REGEN_NO_FLAGS,
		outNewFeat,
		&errList
	);

cleanup:

	/*
	 * options 是独立 ProArray。
	 */
	if (options != NULL)
	{
		ProArrayFree(
			reinterpret_cast<ProArray*>(&options)
		);

		options = NULL;
	}

	/*
	 * 两个 Selection 均由当前函数创建。
	 */
	//if (sketchSelection != NULL)
	//{
	//	ProSelectionFree(&sketchSelection);
	//	sketchSelection = NULL;
	//}

	//if (modelSelection != NULL)
	//{
	//	ProSelectionFree(&modelSelection);
	//	modelSelection = NULL;
	//}

	/*
	 * 只释放 rootTree，不逐个释放已经加入树中的子节点。
	 *
	 * 如果创建失败时仍在这里崩溃，可暂时注释此块，
	 * 先定位 ProFeatureWithoptionsCreate 的返回结果。
	 */
	//if (rootTree != NULL)
	//{
	//	ProElementFree(&rootTree);
	//	rootTree = NULL;
	//}

	return status;
}

ProError CreateFeature::CreateModelFeature() {
	ProError status = PRO_TK_NO_ERROR;

	ProMdl current_model = NULL;

	ProFeature sketch_feat;
	ProFeature new_extrude;

	sketch_feat.owner = NULL;
	sketch_feat.id = -1;
	sketch_feat.type = PRO_TYPE_UNUSED;

	new_extrude.owner = NULL;
	new_extrude.id = -1;
	new_extrude.type = PRO_TYPE_UNUSED;

	status = ProMdlCurrentGet(&current_model);
	if (status != PRO_TK_NO_ERROR) return PRO_TK_GENERAL_ERROR;

	// 拾取草图
	status = PickOneSketchFeature(current_model, &sketch_feat);
	if (status != PRO_TK_NO_ERROR) return PRO_TK_GENERAL_ERROR;

	//// 拾取放置平面
	//status = PickOneSurface(current_model, &sketch_plane_sel);
	//if (status != PRO_TK_NO_ERROR) return PRO_TK_GENERAL_ERROR;

	// 调用你写好的 ExtrudeUseExistSketch
	double depth = 50.0;
	status = ExtrudeUseExistSketch(current_model, sketch_feat, 50.0, &new_extrude);
}
