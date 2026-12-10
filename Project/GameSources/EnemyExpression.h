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

		// 星の回転に関する変数
		float m_starOrbitAngle = 0.0f; // 星の回転角度
		float m_starSelfAngle = 0.0f; // 星の自転角度

		static constexpr int STAR_COUNT = 5; // 星の数
		std::vector<VertexPositionColorTexture> m_vertices;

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

		//１つの星の３D起動座標を計算する関数
		Vec3 RotatingStar(const Vec3& headCenterPos, int index, int totalCount);

		//2D画面上の指定座標・サイズ・回転でi番目の四角形の頂点座標を計算する関数
		void SetQuadVectices(int quadIndex, const Vec2& center2D, float size, float rotAngle);
	};
}