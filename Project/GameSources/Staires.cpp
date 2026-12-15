/*!
@file Staires.cpp
@brief 階段など実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	//初期化
	void Staires::OnCreate()
	{
		AddTag(L"Staires");

		auto ptrTransform = GetComponent<Transform>();
		ptrTransform->SetScale(m_Scale);
		ptrTransform->SetRotation(m_Rotation);
		ptrTransform->SetPosition(m_Position);

		auto ptrDraw = AddComponent<PNTStaticModelDraw>();
		ptrDraw->SetMeshResource(L"Stairs");

		auto ptrColl = AddComponent<CollisionObb>();
		ptrColl->SetFixed(true);

		//ptrDraw->SetEmissive(Col4(1.0f, 0.0f, 1.0f, 1.0f));
		//ptrDraw->SetBlendState(BlendState::Additive);
	}

}
//end basecross
