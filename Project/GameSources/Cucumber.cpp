/*!
@file Cucumber.cpp
@brief キュウリ実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	void Cucumber::OnCreate()
	{
		AddTag(L"Cucumber");

		auto ptrTransform = GetComponent<Transform>();
		ptrTransform->SetScale(m_Scale);
		ptrTransform->SetRotation(m_Rotation);
		ptrTransform->SetPosition(m_Position);

		auto ptrDraw = AddComponent<PNTStaticModelDraw>();
		ptrDraw->SetMeshResource(L"cucumber");
		ptrDraw->SetEmissive(Col4(1.2f));
	}

	void Cucumber::OnUpdate()
	{
		m_lifeTime -= App::GetApp()->GetElapsedTime();

		if (m_isDismissed || m_lifeTime <= 0.0f)
		{
			GetStage()->RemoveGameObject<Cucumber>(GetThis<Cucumber>());
		}
	}

}
//end basecross