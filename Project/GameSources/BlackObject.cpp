/*!
@file InvisibleWall.cpp
@brief 侵入不可オブジェクトなど実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	//初期化
	void BlackObject::OnCreate()
	{
		auto ptrTransform = GetComponent<Transform>();
		ptrTransform->SetScale(m_Scale);
		ptrTransform->SetRotation(m_Rotation);
		ptrTransform->SetPosition(m_Position);

		auto ptrDraw = AddComponent<PNTStaticDraw>();
		ptrDraw->SetMeshResource(L"DEFAULT_CUBE");
		ptrDraw->SetEmissive(Col4(0.0f));
		ptrDraw->SetDiffuse(Col4(0.0f));

	}

	void BlackObject::OnUpdate()
	{

	}

}
//end basecross
