/*!
@file Cucumber.h
@brief キュウリ(サイレントキル用。敵が見ると飛び上がって気絶する)
*/

#pragma once
#include "stdafx.h"

namespace basecross {

	class Cucumber : public GameObject
	{
	private:
		Vec3 m_Scale;
		Vec3 m_Rotation;
		Vec3 m_Position;

		static constexpr float LIFE_TIME = 15.0f; 
		float m_lifeTime = LIFE_TIME;
		bool m_isDismissed = false; 

	public:
		Cucumber(const shared_ptr<Stage>& stage,
			const Vec3& Scale,
			const Vec3& Rotation,
			const Vec3& Position
		) :
			GameObject(stage),
			m_Scale(Scale),
			m_Rotation(Rotation),
			m_Position(Position)
		{}
		virtual ~Cucumber()
		{}

		virtual void OnCreate() override; // 初期化
		virtual void OnUpdate() override; // 更新

		void Dismiss() { m_isDismissed = true; }
	};

}
//end basecross