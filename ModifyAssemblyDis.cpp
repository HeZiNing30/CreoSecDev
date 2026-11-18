#include "pch.h"
#include "framework.h"
#include "ModifyAssemblyDis.h"
#include "ProParameter.h"
#include <string>
#include "practice0711.h"
#include <ProExtrude.h>
#include <ProStdSection.h>
#include <ProSecdim.h>
#include "ProFeature.h"
#include "ProFeatType.h"
//#include "ProElement.h"
//#include "ProModFeat.h"
//#include "ProSolidBody.h"
//#include "ProElemId.h"
//#include "ProFeatForm.h"
//#include "ProSelection.h"
//#include "ProSection.h"
#include "ProDtmCrv.h"   //PRO_CURVE_TYPE_SKETCHED

typedef char ProUtilCname[PRO_NAME_SIZE];
ProError ProDemoSectCreate(double width, double height, double bite_radius, double bite_height,
	ProUtilCname name, ProBoolean alloc, ProSection* p_section);

/// <summary>
/// 模型参数
/// </summary>
void ModifyAssemblyDistance::ComponentFeatVisitAction()
{
	ProModelitem modelitem;
	ProMdlType mdl_type;
	ProError sta;
	ProMdl mdl;
	ProFileName MsgFile;

	ProName ParamName;
	ProParameter paramete;

	ProStringToWstring(MsgFile, (char*)"msg.txt");

	sta = ProMdlCurrentGet(&mdl);
	sta = ProMdlTypeGet(mdl, &mdl_type);
	if (sta != PRO_TK_NO_ERROR || (mdl_type != PRO_MDL_PART && mdl_type != PRO_MDL_ASSEMBLY)) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid"); 
		return;
	}
	sta = ProMdlToModelitem((ProSolid)mdl, &modelitem);

	ProStringToWstring(ParamName, (char*)"TYPE");
	sta = ProParameterInit(&modelitem, ParamName, &paramete);

	ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", Pra::WCharArrToUtf8String(paramete.id), nullptr);

	int window_ID = 0;
	ProWindowCurrentGet(&window_ID);
	ProWindowActivate(window_ID);
}

/// <summary>
/// 寻找零件
/// </summary>
void ModifyAssemblyDistance::GetAssemblyModel()
{
	ProError status = (ProError)0;
	ProSolid solid = nullptr;
	ProName name;
	ProFileName MsgFile;

	ProName ParamName;
	ProParameter paramete;

	ProStringToWstring(MsgFile, (char*)"msg.txt");
	ProStringToWstring(name, (char*)"FT901231_25.PRT");
	//status = ProSolidInit(name, PRO_PART, &solid);
	if (status != PRO_TK_NO_ERROR || !solid) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid");
		return;
	}


	wchar_t solidName;
	ProMdlNameGet(solid, &solidName);
	ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", Pra::WCharArrToUtf8String(&solidName), nullptr);

	int window_ID = 0;
	ProWindowCurrentGet(&window_ID);
	ProWindowActivate(window_ID);
}

ProError VisitAllFeature(ProFeature* p_feature, ProError status, ProAppData app_data)
{
	if (p_feature == NULL)
	{
		return PRO_TK_NO_ERROR; // 跳过无效特征
	}
	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"msg.txt");

	ProFeature** p_feature_array = (ProFeature**)app_data;
	if (p_feature_array == NULL)
	{
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "Callback:p_feature_array is Null");
		return PRO_TK_BAD_INPUTS;
	}

	status = ProArrayObjectAdd((ProArray*)p_feature_array, PRO_VALUE_UNUSED, 1, p_feature);
	if (status != PRO_TK_NO_ERROR)
	{
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "CallBack:"+std::to_string(status));
	}
	return PRO_TK_NO_ERROR;
}
ProError VisitAllDimension(ProDimension* dimension,
	ProError      status,
	ProAppData     data)
{
	if (dimension == NULL)
	{
		return PRO_TK_NO_ERROR; // 跳过无效特征
	}
	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"msg.txt");

	ProDimension** p_feature_array = (ProDimension**)data;
	if (p_feature_array == NULL)
	{
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "Callback:p_feature_array is Null");
		return PRO_TK_BAD_INPUTS;
	}

	status = ProArrayObjectAdd((ProArray*)p_feature_array, PRO_VALUE_UNUSED, 1, dimension);
	if (status != PRO_TK_NO_ERROR)
	{
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "CallBack:" + std::to_string(status));
	}
	return PRO_TK_NO_ERROR;
}
/// <summary>
/// 尺寸操作
/// </summary>
void ModifyAssemblyDistance::ChangeSolidSize()
{
	//TO_DO:
	ProError status;
	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"msg.txt");

	ProMdl mdl;
	status = ProMdlCurrentGet(&mdl);

	ProFeature* feat;
	status = ProArrayAlloc(0, sizeof(ProFeature), 1, (ProArray*)&feat);
	if (status != PRO_TK_NO_ERROR) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "Array:" + std::to_string(status)); // 报错
		return;
	}
	status = ProSolidFeatVisit((ProSolid)mdl, VisitAllFeature ,NULL, &feat);

	if (status != PRO_TK_NO_ERROR) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid", "FeatVisit:" + std::to_string(status)); // 报错
	}

	int array_size = 0;
	status = ProArraySizeGet(feat, &array_size);
	ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", std::to_string(array_size), nullptr);

	ProDimension* dim;
	status = ProArrayAlloc(0, sizeof(ProFeature), 1, (ProArray*)&dim);

	for (int i = 0; i < array_size; i++)
	{
		//int id_feat = 576;
		ProFeature feature;
		status = ProFeatureInit((ProSolid)mdl, feat[i].id, &feature);//id_feat

		//status = ProDimensionValueGet(dim, &value);

		if (feature.type == PRO_FEATURE)
		{
			ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "PRO_FEATURE", std::to_string(feat[i].id));

			ProFeature* feat2 = &feature;
			status = ProFeatureDimensionVisit(feat2, VisitAllDimension, NULL, &dim);
			//if (status != PRO_TK_NO_ERROR) {
			//	ProMessageDisplay(MsgFile, (char*)"NotSolid", "DimensionVisit:" + std::to_string(status));
			//}
			if(status == PRO_TK_NO_ERROR) {
				int array_size2 = 0;
				status = ProArraySizeGet(dim, &array_size2);

				for (int j = 0; j < array_size2; j++)
				{
					double value;
					status = ProDimensionValueGet(dim + j, &value);
					if(status != PRO_TK_NO_ERROR) ProMessageDisplay(MsgFile, (char*)"NotSolid", "ValueGet:" + std::to_string(status));

					if ((dim[j].id) == 98)
					{
						//小坑，j和98得数值是不一样得！dim存放得是类型选择过得特征
						status = ProDimensionValueSet(dim +j, (double)5.0);
						if (status != PRO_TK_NO_ERROR) ProMessageDisplay(MsgFile, (char*)"NotSolid", "ValueSet:" + std::to_string(status));
						status = ProSolidRegenerate((ProSolid)mdl, PRO_REGEN_NO_FLAGS);
					}
					ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", std::to_string(dim[j].type), "Dim:"+std::to_string(dim[j].id));
				}
			}
		}
	}

	ProArrayFree((ProArray*)&feat);
	feat = nullptr;

	ProArrayFree((ProArray*)&dim);
	dim = nullptr;

	int window_ID = 0;
	ProWindowCurrentGet(&window_ID);
	ProWindowRepaint(window_ID);
	ProWindowRefit(window_ID);

	//高光
	ProSelection select;
	ProModelitem modelitem;
	status = ProMdlToModelitem((ProSolid)mdl, &modelitem);
	if (status == PRO_TK_NO_ERROR)
	{
		status = ProSelectionAlloc(NULL, &modelitem, &select);
		if (status == PRO_TK_NO_ERROR)
		{
			status = ProSelectionHighlight(select, PRO_COLOR_SELECTED);
		}
	}

	ProWindowActivate(window_ID);
}

/// <summary>
/// 创建和修改特征
/// </summary>
void ModifyAssemblyDistance::ModifyFeature()
{
	ProError status;
	ProMdl mdl;
	ProFileName MsgFile;
	ProElement e_tree;
	ProElement e_feature_form;
	ProElement e_surf_cut_solid_type;
	ProElement e_is_thin;
	ProElement e_cut_solid_depth;
	ProElement e_cut_solid_depth_from;
	ProElement e_cut_solid_depth_type;
	ProElement e_cut_solid_depth_val;
	ProElement e_cut_solid_depth_to;
	ProElement e_cut_solid_depth_to_type;

	ProElement e_section;
	ProElement e_setup_plane;          //设置平面
	ProElement e_place_plane;          //放置平面
	ProElement e_place_plane_view_dir;
	ProElement e_place_plane_orient_dir;
	ProElement e_place_plane_orient_ref;

	ProSelection *p_select;            //用户交互选择集（ProSelect的输出）
	int n_select;                      //用户选择的对象数量（ProSelect的输出）
	ProElement e_sec_plane;
	ProModelitem mdl_item;
	ProAsmcomppath* comp_path = NULL;  //装配路径指针（初始为空）
	ProSelection model_sel;            //特征创建的父对象
	ProFeatureCreateOptions* opts = 0; //特征创建/重定义选项（如“不完整特征”“补全缺失元素”）
	ProFeature feature;                //最终创建的拉伸特征对象
	ProErrorlist errors;               //特征创建/重定义的错误列表（存储失败原因）
	ProElement create_element = nullptr;
	ProElempath path;
	ProElempathItem path_items[2];
	ProElement sketch_element;         //草绘元素（从特征元素树中提取）
	ProSection section;                //草绘截面对象（存储拉伸的几何形状）
	ProSelection* sketch_refs = nullptr;//草绘参考集（[0]=放置平面，[1]=定向参考）
	ProElement e_material;
	ProElement e_direction;
	ProElement e_sec_plane_orient;

	ProSelection* sketch_selection;    //选择的草绘
	ProSelection* selection_array;


	ProStringToWstring(MsgFile, (char*)"msg.txt");

	//找根元素
	status = ProElementAlloc(PRO_E_FEATURE_TREE, &e_tree);
	//添加特征元素
	status = ProElementAlloc(PRO_E_FEATURE_FORM, &e_feature_form);
	status = ProElementIntegerSet(e_feature_form, PRO_EXTRUDE); //拉伸特征
	status = ProElemtreeElementAdd(e_tree, NULL, e_feature_form);
	//定义几何类型元素
	status = ProElementAlloc(PRO_E_EXT_SURF_CUT_SOLID_TYPE, &e_surf_cut_solid_type);
	status = ProElementIntegerSet(e_surf_cut_solid_type, PRO_EXT_FEAT_TYPE_SOLID); //拉伸是实体
	status = ProElemtreeElementAdd(e_tree, NULL, e_surf_cut_solid_type);
	//定义特征操作元素
	status = ProElementAlloc(PRO_E_REMOVE_MATERIAL, &e_material);
	status = ProElementIntegerSet(e_material, PRO_EXT_MATERIAL_ADD); //拉伸特征，而非切除
	status = ProElemtreeElementAdd(e_tree, NULL, e_material);
	//定义是否薄壁
	status = ProElementAlloc(PRO_EXT_FEAT_FORM_THIN, &e_is_thin);
	status = ProElementIntegerSet(e_is_thin, PRO_EXT_FEAT_FORM_NO_THIN);
	status = ProElemtreeElementAdd(e_tree, NULL, e_is_thin);
	//定义拉伸深度元素
	status = ProElementAlloc(PRO_E_STD_EXT_DEPTH, &e_cut_solid_depth);
	status = ProElemtreeElementAdd(e_tree, NULL, e_cut_solid_depth);
	//定义起始深度元素
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM, &e_cut_solid_depth_from);
	status = ProElemtreeElementAdd(e_cut_solid_depth, NULL, e_cut_solid_depth_from);
	//定义起始深度类型
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM, &e_cut_solid_depth_type);
	status = ProElementIntegerSet(e_cut_solid_depth_type, PRO_EXT_DEPTH_FROM_BLIND); //盲孔（有固定数值）,非到曲面
	status = ProElemtreeElementAdd(e_cut_solid_depth_from, NULL, e_cut_solid_depth_type);
	//定义深度
	status = ProElementAlloc(PRO_E_EXT_DEPTH_FROM_VALUE, &e_cut_solid_depth_val);
	status = ProElementDecimalsSet(e_cut_solid_depth_val, 4); //设置深度值的小数位数
	status = ProElementDoubleSet(e_cut_solid_depth_val, 120.000000);
	status = ProElemtreeElementAdd(e_cut_solid_depth_from, NULL, e_cut_solid_depth_val);
	//定义终止拉伸深度元素
	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO, &e_cut_solid_depth_to);
	status = ProElemtreeElementAdd(e_cut_solid_depth, NULL, e_cut_solid_depth_to);
	//定义终止深度类型
	status = ProElementAlloc(PRO_E_EXT_DEPTH_TO_TYPE, &e_cut_solid_depth_to_type);
	status = ProElementIntegerSet(e_cut_solid_depth_to_type, PRO_EXT_DEPTH_SYMMETRIC);//设置终止深度类型为 “对称拉伸”
	status = ProElemtreeElementAdd(e_cut_solid_depth_to, NULL, e_cut_solid_depth_to_type);
	////定义草图截面元素树
	//status = ProElementAlloc(PRO_E_STD_SECTION ,&e_section);
	//status = ProElemtreeElementAdd(e_tree, NULL, e_section);
	////定义草绘设置平面元素
	//status = ProElementAlloc(PRO_E_STD_SEC_SETUP_PLANE, &e_setup_plane);
	//status = ProElemtreeElementAdd(e_section, NULL, e_setup_plane);
	//sketch_refs = (ProSelection*)calloc(2, sizeof(ProSelection)); //存储放置平面 + 定向参考
	//
	////选择草图放置平面
	//status = ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "Select Surface for sketch placement");
	//status = ProSelect((char*)"datum,surface,sldface,qltface", 1, 
	//	NULL, NULL, NULL, NULL, &p_select, &n_select);//p_select：输出用户选中的放置平面; n_select：输出选中数量
	//if (n_select <= 0) return;
	//else
	//{
	//	status = ProSelectionCopy(p_select[0], &sketch_refs[0]);//将用户选择的放置平面复制到sketch_refs[0]（后续截面创建用）
	//}
	//status = ProElementAlloc(PRO_E_STD_SEC_PLANE, &e_place_plane);
	//status = ProSelectionToReference(p_select[0], &ref1);
	//status = ProElementReferenceSet(e_place_plane, ref1);// 绑定到截面平面元素
	//status = ProElemtreeElementAdd(e_setup_plane, NULL, e_place_plane);
	////设置草绘视图方向为 “侧 1”（放置平面的法向侧)
	//status = ProElementAlloc(PRO_E_STD_SEC_PLANE_VIEW_DIR, &e_place_plane_view_dir);
	//status = ProElementIntegerSet(e_place_plane_view_dir, PRO_SEC_VIEW_DIR_SIDE_ONE);
	//status = ProElemtreeElementAdd(e_setup_plane, NULL, e_place_plane_view_dir);
	////设置草绘定向方向为 “上”
	//status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_DIR, &e_place_plane_orient_dir);
	//status = ProElementIntegerSet(e_place_plane_orient_dir, PRO_SEC_ORIENT_DIR_UP);
	//status = ProElemtreeElementAdd(e_setup_plane, NULL, e_place_plane_orient_dir);

	////选择草图定向参考
	//status = ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "Select Surface for sketch orientation");
	//status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL, NULL, NULL, NULL, &p_select, &n_select);
	//if (n_select <= 0) return;
	//else
	//{
	//	status = ProSelectionCopy(p_select[0], &sketch_refs[1]);
	//}
	//status = ProElementAlloc(PRO_E_STD_SEC_PLANE_ORIENT_REF, &e_place_plane_orient_ref);
	//status = ProSelectionToReference(p_select[0], &ref2);
	//status = ProElementReferenceSet(e_place_plane_orient_ref, ref2);
	//status = ProElemtreeElementAdd(e_setup_plane, NULL, e_place_plane_orient_ref);

	status = ProMdlCurrentGet(&mdl);
	status = ProMdlToModelitem(mdl, &mdl_item);
	status = ProSelectionAlloc(comp_path, &mdl_item, &model_sel);

	// 从消息文件读取提示文本并显示
	status = ProMessageDisplay(MsgFile, (char*)"Test %0s %1s", "Select Surface for sketch orientation");
	// 触发Creo交互选择：仅允许选择“特征（feature）”类型（实际筛选草绘基准曲线）
	status = ProSelect((char*)"feature", 1, NULL, NULL, NULL, NULL, &sketch_selection, &n_select);

	// 若用户未选中任何对象，终止流程
	if (n_select <= 0) return ;
	// 分配选择集数组（大小=选中数量）
	status = ProArrayAlloc(n_select, sizeof(ProSelection), 1, (ProArray*)&selection_array);
	// 复制用户选中的草绘到数组
	status = ProSelectionCopy(sketch_selection[0], &selection_array[0]);

	//分配特征创建选项数组
	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions), 1, (ProArray*)&opts);
	opts[0] = PRO_FEAT_CR_DEFINE_MISS_ELEMS;//设置选项：补全缺失元素（如截面、材料侧）
	//opts[0] = PRO_FEAT_CR_INCOMPLETE_FEAT;
	//创建特征
	status = ProFeatureSketchedWithOptionsCreate(model_sel, e_tree, opts, selection_array, PRO_REGEN_NO_FLAGS, &feature, &errors);// 用户选中的草绘数组
	status = ProArrayFree((ProArray*)&opts);// 释放选项数组内存（避免泄漏）
	////提取已创建特征的元素树
	//status = ProFeatureElemtreeExtract(&feature, NULL, PRO_FEAT_EXTRACT_NO_OPTS, &create_element);
	////定位草图元素
	//path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	//path_items[0].path_item.elem_id = PRO_E_STD_SECTION;
	//path_items[1].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	//path_items[1].path_item.elem_id = PRO_E_SKETCHER;
	//status = ProElempathAlloc(&path);
	//status = ProElempathDataSet(path, path_items, 2);
	////获取草图截面
	//status = ProElemtreeElementGet(create_element, path, &sketch_element);
	//status = ProElementSpecialvalueGet(sketch_element, NULL,  (void **) &section);

	////自定义草图截面

	////设置材料侧为 “侧 1”（截面的法向侧 1 添加材料）
	//path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	//path_items[0].path_item.elem_id = PRO_E_STD_MATRLSIDE;
	//status = ProElempathAlloc(&path);
	//status = ProElempathDataSet(path, path_items, 1);
	//status = ProElemtreeElementGet(create_element, path, &e_material);
	//status = ProElementIntegerSet(e_material, PRO_EXT_MATERIAL_SIDE_ONE);
	//ProElempathFree(&path);
	////设置拉伸方向为 “侧 2”（截面的法向侧 2）
	//path_items[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	//path_items[0].path_item.elem_id = PRO_E_STD_DIRECTION;
	//status = ProElempathAlloc(&path);
	//status = ProElempathDataSet(path, path_items, 1);
	//status = ProElemtreeElementGet(create_element, path, &e_direction);
	//status = ProElementIntegerSet(e_direction, PRO_EXT_CR_IN_SIDE_TWO);
	//ProElempathFree(&path);

	////重定义特征
	//status = ProSelectionAsmcomppathGet(model_sel, comp_path);
	//status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions), 1, (ProArray*)&opts);
	//opts[0] = PRO_FEAT_CR_DEFINE_MISS_ELEMS;
	//status = ProFeatureWithoptionsRedefine(comp_path, &feature, create_element, opts, PRO_REGEN_NO_FLAGS, &errors);
	//status = ProArrayFree((ProArray*)&opts);

	status = ProFeatureElemtreeFree(&feature, create_element); // 释放特征元素树
	status = ProElementFree(&e_tree); // 释放根元素
	//free(sketch_refs); // 释放动态分配的选择集
}
ProError ModifyAssemblyDistance::SketchedCurveCreate()
{
	ProReference ref1;                 //草绘放置参考平面
	ProReference ref2;                 //草绘定向参考平面
	// 特征创建基础变量
	ProErrorlist errors;
	ProMdl model;
	ProModelitem model_item;
	ProSelection model_section;
	ProFeature feat;
	ProFeatureCreateOptions *opts = 0;
	// 元素路径
	ProElempath path;
	ProElempathItem path_item[2];
	// 截面相关
	ProSection section;
	// 装配路径
	ProAsmcomppath p_comp_path;
	ProAsmcomppath *comp_path = NULL;
	// 截面参数
	ProValue value;
	double width;
	double height;
	double bite_radius;
	double bite_height;
	char name[PRO_NAME_SIZE];
	ProBoolean alloc;
	// 元素树节点
	ProElement sketch_tree;      //草绘器节点
	ProElement create_elemtree;  //特征提取的元素树
	ProElement e_feature_tree;   //根节点
	ProElement e_feature_type;   //特征类型节点
	ProElement e_curve_type;     //曲线类型节点
	ProElement e_section;        //标准截面节点
	ProElement e_sec_method;     //截面方法节点
	ProElement e_sec_setup_plane;//截面放置平面父节点
	ProElement e_sec_plane;      //截面放置平面节点
	ProElement e_sketcher;       //草绘器节点
	ProElement e_sec_plane_view_dir;//视图方向节点
	ProElement e_sec_plane_ori_dir; //定向方向节点
	ProElement e_sec_plane_ori_ref; //定向参考节点
	// 选择集
	ProSelection* sketch_refs;
	
	ProError status;
	ProValueData value_data;
	ProSelection* p_select;
	int n_select;
	ProBoolean 	is_interactive = PRO_B_TRUE; // 交互模式（始终开启）
	ProFileName MsgFile;

	ProStringToWstring(MsgFile, (char*)"msg.txt");

	status = ProElementAlloc(PRO_E_FEATURE_TREE, &e_feature_tree);
	// 添加特征类型元素
	status = ProElementAlloc(PRO_E_FEATURE_TYPE, &e_feature_type);
	status = ProElementIntegerSet(e_feature_type, PRO_FEAT_CURVE);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_feature_type);
	// 添加曲线类型元素
	status = ProElementAlloc(PRO_E_CURVE_TYPE, &e_curve_type);
	status = ProElementIntegerSet(e_curve_type, PRO_CURVE_TYPE_SKETCHED);
	status = ProElemtreeElementAdd(e_feature_tree, NULL, e_curve_type);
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
	status = ProSelect((char*)"datum,surface,sldface,qltface", 1, NULL,NULL, NULL, NULL, &p_select, &n_select);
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

	// 创建不完整的草绘曲线特征
	status = ProMdlCurrentGet(&model);
	status = ProMdlToModelitem(model, &model_item);
	status = ProSelectionAlloc(comp_path, &model_item, &model_section);
	status = ProArrayAlloc(1, sizeof(ProFeatureCreateOptions), 1, (ProArray*) & opts);
	opts[0] = PRO_FEAT_CR_INCOMPLETE_FEAT;
	status = ProFeatureWithoptionsCreate(model_section, e_feature_tree, opts, PRO_REGEN_NO_FLAGS, &feat, &errors);
	status = ProArrayFree((ProArray*)&opts);

	// 提取特征元素树+定位section
	status = ProFeatureElemtreeExtract(&feat, NULL, PRO_FEAT_EXTRACT_NO_OPTS, &create_elemtree);
	path_item[0].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_item[0].path_item.elem_id = PRO_E_STD_SECTION; //标准截面
	path_item[1].type = PRO_ELEM_PATH_ITEM_TYPE_ID;
	path_item[1].path_item.elem_id = PRO_E_SKETCHER;  //草绘器
	status = ProElempathAlloc(&path);
	status = ProElempathDataSet(path, path_item, 2);
	status = ProElemtreeElementGet(create_elemtree, path, &sketch_tree); //根据路径获取PRO_E_SKETCHER元素
	status = ProElementSpecialvalueGet(sketch_tree, NULL, (ProArray*) & section);//从草绘器节点中提取 Section 句柄

	//自定义画图
	double sketched_width = 80.0;          // 矩形宽度
	double sketched_height = 50.0;         // 矩形高度
	double sketched_bite_radius = 8.0;     // 缺口半径
	double sketched_bite_height = 12.0;     // 缺口中心高度
	ProBoolean sketched_alloc = PRO_B_FALSE; // 关键：设为 FALSE（section 已由 Creo 初始化，无需重新分配）
	// 调用 ProDemoSectCreate，将截面填充到 Creo 初始化的 section 句柄中
	status = ProDemoSectCreate(sketched_width, sketched_height, sketched_bite_radius,
		sketched_bite_height, (char*)"Fuck", sketched_alloc, &section);
	// 错误检查：如果截面创建失败，直接终止（避免后续重定义出错）
	if (status != PRO_TK_NO_ERROR) {
		ProMessageDisplay(MsgFile, (char*)"NotSolid", std::to_string(status));
		// 释放已分配的资源，避免内存泄漏
		ProArrayFree((ProArray*)&opts);
		ProElementFree(&e_feature_tree);
		return status;
	}

	// 重定义特征
	status = ProSelectionAsmcomppathGet(model_section, &p_comp_path);
	status = ProArrayAlloc(2, sizeof(ProFeatureCreateOptions), 1, (ProArray*) & opts);
	opts[0] = PRO_FEAT_CR_DEFINE_MISS_ELEMS;
	status = ProFeatureWithoptionsRedefine(&p_comp_path, &feat, create_elemtree, opts, PRO_REGEN_NO_FLAGS, &errors);
	status = ProArrayFree((ProArray*) & opts);

	// 释放内存
	status = ProFeatureElemtreeFree(&feat, create_elemtree);
	status = ProElementFree(&e_feature_tree);
	ProElempathFree(&path); // 释放路径
	free(sketch_refs);      // 释放草绘参考数组

	int window_ID = 0;
	ProWindowCurrentGet(&window_ID);
	ProWindowRepaint(window_ID);
	ProWindowRefit(window_ID);
	ProWindowActivate(window_ID);

	return (status);
}

ProError ProDemoSectCreate(double width,double height,double bite_radius,double bite_height,
	ProUtilCname name,ProBoolean alloc,ProSection* p_section)
{
	ProError status, solve_status;
	ProSection section;
	ProName wname;
	Pro2dArcdef arc;                           //2D圆弧定义（左侧缺口)
	Pro2dLinedef line;                         //2D直线定义（矩形四边）
	int bottom_id, right_id, top_id, 
		left_top_id, left_bottom_id, arc_id;
	int width_dim, height_dim, 
		bite_height_dim, bite_radius_dim;
	ProSectionPointType pnt_types[2];          // 尺寸参考点类型
	Pro2dPnt point;                            //尺寸标注位置
	int n_errors, e;                           // 错误数量 + 循环变量
	ProWSecerror        errors;                // 截面求解错误列表
	ProMsg              wmsg;                  // Creo宽字符错误信息
	char                msg[PRO_PATH_SIZE];    // 转换后的ASCII错误信息
	int                 dims[2];               // 多元素尺寸参考ID数组
	double PI = 3.141592653589793;

	ProFileName MsgFile;
	ProStringToWstring(MsgFile, (char*)"msg.txt");

	// 尺寸合理性，避免极小值
	if (width < INT_MIN || height < INT_MIN)
		return PRO_TK_ABORT;
	if (bite_height <= bite_radius)
		return PRO_TK_ABORT;
	if (bite_height + bite_radius > height)
		return PRO_TK_ABORT;
	if (bite_radius >= width)
		return PRO_TK_ABORT;
	//分配草图元素
	if (alloc == PRO_B_TRUE)
		status = ProSection2DAlloc(&section);
	else
	{
		section = *p_section;
	}
	//设置截面名称元素
	ProStringToWstring(wname, name);
	status = ProSectionNameSet(section, wname);
	//设置截面精度
	status = ProSectionEpsilonSet(section, 0.5);

	//添加矩形几何元素,逐个添加矩形的边和左侧半圆形缺口
	// 底边直线
	line.type = PRO_2D_LINE;
	line.end1[0] = 0.0; //起点x坐标
	line.end1[1] = 0.0; //起点y坐标
	line.end2[0] = width + 0.1; //终点X坐标（宽+0.1，预留求解余量）
	line.end2[1] = 0.0; //终点Y坐标
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&line, &bottom_id);
	// 右侧直线
	line.type = PRO_2D_LINE;
	line.end1[0] = width + 0.1;
	line.end1[1] = 0.0;
	line.end2[0] = width;
	line.end2[1] = height;
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&line, &right_id);
	// 顶边直线
	line.type = PRO_2D_LINE;
	line.end1[0] = width;
	line.end1[1] = height;
	line.end2[0] = 0.0;
	line.end2[1] = height;
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&line, &top_id);
	// 左边缺口上方直线
	line.type = PRO_2D_LINE;
	line.end1[0] = 0.0;
	line.end1[1] = bite_height - bite_radius;
	line.end2[0] = 0.0;
	line.end2[1] = 0.0;
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&line, &left_top_id);
	// 左侧缺口下方直线
	line.type = PRO_2D_LINE;
	line.end1[0] = 0.0;
	line.end1[1] = height;
	line.end2[0] = 0.0;
	line.end2[1] = bite_height + bite_radius;
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&line, &left_bottom_id);
	// 左侧半圆形缺口圆弧
	arc.type = PRO_2D_ARC;
	arc.center[0] = 0.0;
	arc.center[1] = bite_height;
	arc.start_angle = PI * 1.5;          // 起始角度=270°（X轴逆时针）
	arc.end_angle = PI / 2.0;          // 终止角度=90°（形成半圆形）
	arc.radius = bite_radius;       // 圆弧半径=缺口半径
	status = ProSectionEntityAdd(section, (Pro2dEntdef*)&arc, &arc_id);

	//添加尺寸约束（手动创建的几何需要添加尺寸约束）
	// 添加矩形宽度尺寸
	point[0] = width / 2.0;                // 尺寸标注位置X=宽的一半
	point[1] = height + 10.0;            // 尺寸标注位置Y=高+10（顶边上方）
	pnt_types[0] = PRO_ENT_WHOLE;        // 尺寸参考类型=整个顶边直线
	status = ProSecdimCreate(section, &top_id, pnt_types, 1, PRO_TK_DIM_LINE, point, &width_dim);
	// 添加矩形高度尺寸
	point[0] = width + 1.0;              // 标注位置X=宽+1（右侧边右侧）
	point[1] = height / 2.0;               // 标注位置Y=高的一半
	pnt_types[0] = PRO_ENT_WHOLE;
	status = ProSecdimCreate(section, &right_id, pnt_types, 1, PRO_TK_DIM_LINE, point, &height_dim);
	// 添加缺口中心高度尺寸
	point[0] = -1.0;                     // 标注位置X=-1（左侧边左侧）
	point[1] = bite_height / 2.0;          // 标注位置Y=缺口中心高度的一半
	dims[0] = bottom_id;                // 参考1=底边直线
	dims[1] = arc_id;                   // 参考2=缺口圆弧（中心）
	pnt_types[0] = PRO_ENT_WHOLE;        // 参考1类型=整个底边
	pnt_types[1] = PRO_ENT_CENTER;       // 参考2类型=圆弧中心
	status = ProSecdimCreate(section, dims, pnt_types, 2, PRO_TK_DIM_LINE_POINT, point, &bite_height_dim);
	// 添加缺口半径尺寸
	point[0] = bite_radius + 1.0;        // 标注位置X=半径+1（圆弧右侧）
	point[1] = bite_height;              // 标注位置Y=缺口中心高度
	pnt_types[0] = PRO_ENT_WHOLE;
	status = ProSecdimCreate(section, &arc_id, pnt_types, 1, PRO_TK_DIM_RAD, point, &bite_radius_dim);
	ProMessageDisplay(MsgFile, (char*)"NotSolid", std::to_string(status));
	
	//分配截面求解错误结构
	status = ProSecerrorAlloc(&errors);

	//求解截面
	solve_status = ProSectionSolve(section, &errors);
	if (solve_status != PRO_TK_NO_ERROR)
	{
		status = ProSecerrorCount(&errors, &n_errors);  // 获取错误数量
		for (e = 0; e < n_errors; e++)
		{
			status = ProSecerrorMsgGet(errors, e, wmsg);  // 获取第e个错误信息（宽字符）
			ProWstringToString(msg, wmsg);                // 宽字符→ASCII
			ProMessageDisplay(MsgFile, (char*)"NotSolid", Pra::WCharArrToUtf8String(wmsg));
		}
		return status;  // 求解失败，终止函数
	}
	status = ProSecerrorFree(&errors);  // 求解成功，释放错误列表内存
	//保存截面模型
	status = ProMdlSave(section);
	*p_section = section;  // 将创建好的Section Model句柄赋值给输出参数
}
/// <summary>
/// 创建截面草图
/// </summary>
void ModifyAssemblyDistance::CreateUserSection()
{
	//ProSection section;
	//int line_id[1], width_dim;
	//Pro2dPnt point;
	//ProSectionPointType pnt_type[1];
	//line_id[0] = 1;
	//point[0] = 5.0;
	//point[1] = 1.0;
	//pnt_type[0] = PRO_ENT_WHOLE;
	//ProSecdimCreate(section, line_id, pnt_type, 1,
	//	PRO_TK_DIM_LINE, point,
	//	&width_dim);
	ProError status;
	double width;
	double height;
	double bite_radius;
	double bite_height;
	char* name = (char*)"Cu";
	ProBoolean alloc;
	char filename[PRO_NAME_SIZE];
	ProSection section;
	int win_id;
	ProMacro wmacro;
	char *macro = (char*)"#MODE;#SKETCHER;#SEARCH/RETR;#IN SESSION;#TEST.SEC;";//宏命令，作用是 “进入草绘器→检索会话中的 TEST.SEC 截面”
	//设置截面参数
	width = 80;
	height = 50;
	bite_radius = 8;
	bite_height = 12;
	alloc = PRO_B_TRUE;
	status = ProDemoSectCreate(width, height, bite_radius, bite_height, name, alloc, &section);
	//显示截面
	ProStringToWstring(wmacro, macro);
	ProMacroLoad(wmacro);
}
