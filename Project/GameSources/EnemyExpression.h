#pragma once
#include "stdafx.h"

namespace basecross
{
	class Enemy;

	class EnemyExpression : public GameObject
	{
		std::shared_ptr<Transform> m_transComp;
		std::shared_ptr<PCStaticDraw> m_drawComp;
		std::weak_ptr<Enemy> m_enemy;


	public:
		EnemyExpression(const std::shared_ptr<Stage>& stage) :
			GameObject(stage)
		{}

		virtual ~EnemyExpression()
		{}

		virtual void OnCreate() override;
		virtual void OnUpdate() override;
	};
}