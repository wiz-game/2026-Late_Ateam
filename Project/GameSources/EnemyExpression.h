#pragma once
#include "stdafx.h"

namespace basecross
{
	class Enemy;

	class EnemyExpression : public GameObject
	{
		std::shared_ptr<Transform> m_transComp;
		std::shared_ptr<PCTSpriteDraw> m_drawComp;
		std::weak_ptr<Enemy> m_enemy;


	public:
		EnemyExpression(const std::shared_ptr<Stage>& stage,
			const std::weak_ptr<Enemy> enemy) :
			GameObject(stage),
			m_enemy(enemy)
		{}

		virtual ~EnemyExpression()
		{}

		virtual void OnCreate() override;
		virtual void OnUpdate() override;
	};
}