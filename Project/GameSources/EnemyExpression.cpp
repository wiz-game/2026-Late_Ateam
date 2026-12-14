#include "stdafx.h"
#include "Enemy.h"
#include "EnemyExpression.h"

namespace basecross
{
	void EnemyExpression::OnCreate()
	{
		m_transComp = GetComponent<Transform>();
		m_transComp->SetScale(Vec3(1.0f));
		m_transComp->SetRotation(Vec3(0.0f));
		m_transComp->SetPosition(Vec3(0.0f));
		
		//星五個分（STAR_COUNT枚）の四角形ポリゴン（４頂点×５、６インデックス×５）を作成
		m_vertices.resize(STAR_COUNT * 4);
		std::vector<uint16_t> indices;
		
		for(int i = 0; i < STAR_COUNT; i++)
		{
			uint16_t base = static_cast<uint16_t>(i * 4);

			m_vertices[base + 0] = VertexPositionColorTexture(Vec3(-0.5f,  0.5f, 0.0f), Vec4(1.0f), Vec2(0.0f, 0.0f));
			m_vertices[base + 1] = VertexPositionColorTexture(Vec3( 0.5f,  0.5f, 0.0f), Vec4(1.0f), Vec2(1.0f, 0.0f));
			m_vertices[base + 2] = VertexPositionColorTexture(Vec3(-0.5f, -0.5f, 0.0f), Vec4(1.0f), Vec2(0.0f, 1.0f));
			m_vertices[base + 3] = VertexPositionColorTexture(Vec3( 0.5f, -0.5f, 0.0f), Vec4(1.0f), Vec2(1.0f, 1.0f));

			indices.push_back(base + 0);
			indices.push_back(base + 1);
			indices.push_back(base + 2);
			indices.push_back(base + 1);
			indices.push_back(base + 3);
			indices.push_back(base + 2);

		}

		m_drawComp = AddComponent<PCTSpriteDraw>(m_vertices, indices);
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
		bool isEffectStart = enemy->GetEffect();

		auto camera = GetStage()->GetView()->GetTargetCamera();
		//ワールド座標をスクリーン座標に変換
		Mat4x4 vp = camera->GetViewMatrix() * camera->GetProjMatrix();
		float halfW = App::GetApp()->GetGameWidth() * 0.5f;
		float halfH = App::GetApp()->GetGameHeight() * 0.5f;
		//Enemyの位置
		Vec3 enemyPos = enemy->GetComponent<Transform>()->GetPosition();

		if (isStun && isEffectStart)
		{
			//スタン中：星を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Star");

			float delta = App::GetApp()->GetElapsedTime();
			m_starOrbitAngle += 4.0f * delta;
			m_starSelfAngle += 6.0f * delta;

			//スタン中は頭上の位置を少し下げる
			Vec3 headCenter = enemyPos + Vec3(0.0f, 1.0f, 0.0f);

			//Enemyが壁の後ろにあるかどうかを判定
			bool isBehindWall = enemy->IsBlockedByWall(camera->GetEye(), headCenter);
			if (isBehindWall)
			{
				//壁の後ろにある場合は薄くして表示
				m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 0.3f));
			}
			else
			{
				//壁の後ろにない場合は通常表示
				m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 1.0f));
			}


			for (int i = 0; i < STAR_COUNT; i++)
			{
				//星を回転させる
				Vec3 starWorldPos = RotatingStar(headCenter, i, STAR_COUNT);
				Vec3 toTarget = starWorldPos - camera->GetEye();

				if (dot(toTarget, camera->GetAt() - camera->GetEye()) <= 0.0f)
				{
					SetQuadVectices(i, Vec2(0.0f), 0.0f, 0.0f);
					continue;
				}

				Vec4 clipPos = Vec4(starWorldPos, 1.0f) * vp;
				if (clipPos.w != 0.0f)
				{
					float ndcX = clipPos.x / clipPos.w;
					float ndcY = clipPos.y / clipPos.w;
					Vec2 screenPos(ndcX * halfW, ndcY * halfH);

					float selfRot = m_starSelfAngle + (XM_2PI * i / STAR_COUNT);
					SetQuadVectices(i, screenPos, 35.0f, selfRot);
				}
			}
			m_drawComp->UpdateVertices(m_vertices);
			return;

		}
		
		m_starOrbitAngle = 0.0f;
		m_starSelfAngle = 0.0f;
		float iconScale = 0.0f;
		
		if (state == Enemy::EnemyState::Chase || gauge >= 1.0f)
		{
			//追跡中・発見：「！」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Exclamation");
			iconScale = 100.0f;
		}
		else if (state == Enemy::EnemyState::Alert || state == Enemy::EnemyState::Search || gauge > 0.0f)
		{
			//警戒中・捜索中：「？」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Question");//警戒中のテクスチャ

			//警戒ゲージの値に応じて大きさを変える
			iconScale = 60.0f + gauge * 32.0f;
		}
		else if (state == Enemy::EnemyState::Churu)
		{
			//チュール発見：「heart」を表示
			SetDrawActive(true);
			m_drawComp->SetTextureResource(L"Heart");
			iconScale = 40.0f;
		}
		else
		{
			//巡回中等：非表示
			SetDrawActive(false);
			return;
		}

		Vec3 headWorldPos = enemyPos + Vec3(0.5f,1.5f,0.0f);
		Vec3 toTarget = headWorldPos - camera->GetEye();

		if (dot(toTarget, camera->GetAt() - camera->GetEye()) <= 0.0f)
		{
			//Enemyがカメラの後ろにある場合は非表示
			SetDrawActive(false);
			return;
		}

		//Enemyが壁の後ろにあるかどうかを判定
		bool isBehindWall = enemy->IsBlockedByWall(camera->GetEye(), headWorldPos);
		if (isBehindWall)
		{
			//壁の後ろにある場合は薄くして表示
			m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 0.3f));
		}
		else
		{
			//壁の後ろにない場合は通常表示
			m_drawComp->SetDiffuse(Vec4(1.0f, 1.0f, 1.0f, 1.0f));
		}

		Vec4 clipPos = Vec4(headWorldPos, 1.0f) * vp;

		if (clipPos.w != 0.0f)
		{
			//クリップ空間座標をNDC座標に変換
			float ndcX = clipPos.x / clipPos.w;
			float ndcY = clipPos.y / clipPos.w;
			Vec2 screenPos(ndcX* halfW, ndcY* halfH);

			SetQuadVectices(0, screenPos, iconScale, 0.0f);
			for (int i = 1; i < STAR_COUNT; i++)
			{
				SetQuadVectices(i, Vec2(0.0f), 0.0f, 0.0f);
			}
			m_drawComp->UpdateVertices(m_vertices);
		}
	}

	//１つの星の３D起動座標を計算する関数
	Vec3 EnemyExpression::RotatingStar(const Vec3& headCenterPos, int index, int totalCount)
	{
		float elapsedTime = App::GetApp()->GetElapsedTime();

		float radius = 0.5f; // 回転半径

		//円の傾き（X軸を75度傾けて、頭上で水平気味の輪にする）
		XMMATRIX rotMat = XMMatrixRotationRollPitchYaw(
			XMConvertToRadians(75.0f), 
			XMConvertToRadians(0.0f),
			XMConvertToRadians(0.0f)
		);

		//等間隔に配置する角度（360 / 個数　* 番号）
		float individualAngle = m_starOrbitAngle + (XM_2PI * index / totalCount);

		//ローカル空間での円軌道計算
		Vec3 localOffset(
			radius * cosf(individualAngle),
			radius * sinf(individualAngle),
			0.0f
		);
		
		//回転行列を適用して傾ける
		XMVECTOR vOffset = XMLoadFloat3(&localOffset);
		XMVECTOR vRotated = XMVector3TransformCoord(vOffset, rotMat);

		//中心座標を足してワールド座標に変換
		XMVECTOR vFinal = XMVectorAdd(vRotated, XMLoadFloat3(&headCenterPos));
		Vec3 finalPos;
		XMStoreFloat3(&finalPos, vFinal);

		return finalPos;
	}

	//2D画面上の指定座標・サイズ・回転でi番目の四角形の頂点座標を計算する関数
	void EnemyExpression::SetQuadVectices(int quadIndex, const Vec2& center2D, float size, float rotAngle)
	{
		int base = quadIndex * 4;
		float half = size * 0.5;

		float c = cosf(rotAngle);
		float s = sinf(rotAngle);

		Vec2 corners[4] =
		{
			Vec2(-half,  half),
			Vec2( half,  half),
			Vec2(-half, -half),
			Vec2( half, -half),
		};


		for (int i = 0; i < 4; i++)
		{
			float rx = corners[i].x * c - corners[i].y * s;
			float ry = corners[i].x * s + corners[i].y * c;
			m_vertices[base + i].position = Vec3(center2D.x + rx, center2D.y + ry, 0.0f);
		}
	}

}
