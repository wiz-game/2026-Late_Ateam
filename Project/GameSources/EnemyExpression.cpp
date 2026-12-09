#include "stdafx.h"
#include "Enemy.h"
#include "EnemyExpression.h"

namespace basecross
{
	void EnemyExpression::OnCreate()
	{

		std::vector<VertexPositionColorTexture> vertices =
		{
			{VertexPositionColorTexture(Vec3(-0.5f,  0.5f, 0.0f), Vec4(1.0f, 1.0f, 1.0f, 1.0f), Vec2(0.0f, 0.0f))},
			{VertexPositionColorTexture(Vec3( 0.5f,  0.5f, 0.0f), Vec4(1.0f, 1.0f, 1.0f, 1.0f), Vec2(1.0f, 0.0f))},
			{VertexPositionColorTexture(Vec3(-0.5f, -0.5f, 0.0f), Vec4(1.0f, 1.0f, 1.0f, 1.0f), Vec2(0.0f, 1.0f))},
			{VertexPositionColorTexture(Vec3( 0.5f, -0.5f, 0.0f), Vec4(1.0f, 1.0f, 1.0f, 1.0f), Vec2(1.0f, 1.0f))}
		};

		std::vector<uint16_t> indices = 
		{	
			0, 1, 2,
			2, 1, 3
		};

		m_transComp = AddComponent<Transform>();
		m_transComp->SetScale(Vec3(64.0f, 64.0f, 1.0f));
		m_transComp->SetRotation(Vec3(0.0f, 0.0f, 0.0f));
		m_transComp->SetPosition(Vec3(1.0f, 1.5f, 0.0f));//Enemyの頭上に表示

		m_drawComp = AddComponent<PCTSpriteDraw>(vertices, indices);
		m_drawComp->SetSamplerState(SamplerState::LinearClamp);//テクスチャの補間方法を設定
		m_drawComp->SetTextureResource(L"Question");//初期テクスチャ

		SetAlphaActive(true);//半透明を有効にする
		SetDrawActive(false);//最初は非表示にする
	}

	void EnemyExpression::OnUpdate()
	{
		auto enemy = m_enemy.lock();
		if (!enemy)
		{
			//Enemyが消えていたら自分も消える
			GetStage()->RemoveGameObject<EnemyExpression>(GetThis<EnemyExpression>());
			return;
		}

		auto state = enemy->GetState();
		float gauge = enemy->GetAlertGauge();
		bool isStun = enemy->GetStun();

		if (isStun)return; //気絶中は表示しない

		if (state == Enemy::EnemyState::Chase || gauge >= 1.0f)
		{
			//追跡中・発見：「！」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Exclamation");
			m_transComp->SetScale(Vec3(100.0f, 100.0f, 1.0f));
		}
		else if (state == Enemy::EnemyState::Alert || state == Enemy::EnemyState::Search || gauge > 0.0f)
		{
			//警戒中・捜索中：「？」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Question");//警戒中のテクスチャ

			//警戒ゲージの値に応じて大きさを変える
			float scale = 60.0f + gauge * 32.0f;
			m_transComp->SetScale(Vec3(scale, scale, 1.0f));
		}
		else if (state == Enemy::EnemyState::Churu)
		{
			//追跡中・発見：「heart」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Heart");
			m_transComp->SetScale(Vec3(30.0f, 30.0f, 1.0f));
		}
		else
		{
			//巡回中等：非表示
			SetDrawActive(false);
			return;
		}

		//Enemyの位置に追従する
		Vec3 enemyPos = enemy->GetComponent<Transform>()->GetPosition();
		Vec3 headWorldPos = enemyPos + Vec3(0.5f, 1.5f, 0.0f);//Enemyの頭上に表示
		
		//カメラの取得
		auto camera = GetStage()->GetView()->GetTargetCamera();


		Vec3 toTarget = headWorldPos - camera->GetEye();
		if (dot(toTarget, camera->GetAt() - camera->GetEye()) <= 0.0f)
		{
			//Enemyがカメラの後ろにある場合は非表示
			SetDrawActive(false);
			return;
		}

		bool isBehindWall = enemy->IsBlockedByWall(camera->GetEye(), headWorldPos);

		if (isBehindWall)
		{
			//Enemyが壁の後ろにある場合は非表示
			//SetDrawActive(false);
			//return;

			m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 0.3f));//壁の後ろにある場合は薄くして表示

		}
		else
		{
			m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 1.0f));//壁の後ろにない場合は通常表示
		}

		//ワールド座標をスクリーン座標に変換
		Mat4x4 vp = camera->GetViewMatrix() * camera->GetProjMatrix();
		Vec4 clipPos = Vec4(headWorldPos, 1.0f) * vp;

		if (clipPos.w != 0.0f)
		{
			//クリップ空間座標をNDC座標に変換
			float ndcX = clipPos.x / clipPos.w;
			float ndcY = clipPos.y / clipPos.w;

			//NDC座標をスクリーン座標に変換
			float halfW = App::GetApp()->GetGameWidth() * 0.5f;
			float halfH = App::GetApp()->GetGameHeight() * 0.5f;

			//スクリーン座標をTransformコンポーネントに反映
			m_transComp->SetPosition(Vec3(ndcX * halfW, ndcY * halfH, 0.0f));
		}
	}
}
