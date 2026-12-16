/*!
@file Player.cpp
@brief プレイヤーなど実体
*/

#include "stdafx.h"
#include "Project.h"

namespace basecross {

	void Player::OnCreate()
	{
		//各コンポーネントの初期化
		InitDrawComp();
		InitTransComp();

		auto ptrColl = AddComponent<CollisionCapsule>();   // CollisionSphere から変更
		ptrColl->SetMakedRadius(COLL_RADIUS);
		ptrColl->SetMakedHeight(COLL_LENGTH);
		ptrColl->SetDrawActive(false);

		// 壁・床の押し戻しはJolt側で行うので、BaseCross側の判定は「当たった」という通知にだけ使う
		ptrColl->SetAfterCollision(AfterCollision::None);

		// Jolt側のキャラクターコントローラー
		InitController();
	}

	void Player::OnUpdate()
	{
		// サイレントキルできる敵を探す
		UpdateSilentKillTarget();

		//プレイヤーの動き
		NormalMove();

		// アイテムのクールタイムを減らす
		m_itemCoolTime = (std::max)(m_itemCoolTime - App::GetApp()->GetElapsedTime(), 0.0f);

		// アイテムの使用
		if (GetIsItemPressed())
		{
			UseItem();
		}

		// サイレントキル(選択肢が出ているときだけ)
		if (GetCanSilentKill() && GetIsSilentKillPressed())
		{
			auto target = m_silentKillTarget.lock();
			if (target)
			{
				PlaceCucumber(target);
			}
		}
		m_ptrDraw->UpdateAnimation(App::GetApp()->GetElapsedTime());
	}


	void Player::OnCollisionEnter(shared_ptr<GameObject>& Other)
	{
		auto& app = App::GetApp();
		auto scene = app->GetScene<Scene>();

		if (Other->FindTag(L"Koban"))
		{
			SoundManager::Instance().PlaySE(L"SE_Koban", false);
			m_canClear = true;
		}

		if (Other->FindTag(L"ClearObject"))
		{
			if (m_canClear == true)
			{
				SoundManager::Instance().StopBGM();
				PostEvent(0.0f, GetThis<Player>(), scene, L"ToClearStage");
				m_canClear = false;
			}
		}

		if (Other->FindTag(L"Staires"))
		{
			// 二重に切り替えない
			if (!m_isChangingStage)
			{
				int nowStage = scene->GetLoadStageNumber();
				int nextStage = scene->GetLoadStageNumber() + 1;
				int prevStage = scene->GetLoadStageNumber() - 1;

				if (scene->GetLoadStageNumber() == 2)
				{
					if (GetIsStageFileExist(nextStage))
					{
						m_isChangingStage = true;
						scene->SetLoadStageNumber(nextStage);
						PostEvent(0.0f, GetThis<Player>(), scene, L"ToGameStage");
					}
				}
				else if (scene->GetLoadStageNumber() == 3)
				{
					if (GetIsStageFileExist(prevStage))
					{
						m_isChangingStage = true;
						scene->SetLoadStageNumber(prevStage);
						PostEvent(0.0f, GetThis<Player>(), scene, L"ToGameStage");
					}
				}
			}
		}

		if (Other->FindTag(L"Enemy"))
		{
			auto enemy = dynamic_pointer_cast<Enemy>(Other);
			bool isStunned = enemy->GetStun();
			if (!isStunned)
			{
				SoundManager::Instance().StopBGM();
				PostEvent(0.0f, GetThis<Player>(), scene, L"ToGameOverStage");
			}
		}
	}

	void Player::OnCollisionExecute(shared_ptr<GameObject>&Other)
	{
		
	}

	void Player::OnCollisionExit(shared_ptr<GameObject>&Other)
	{
		
	}

	bool Player::IsJampPressed()
	{
		auto& app = App::GetApp();
		auto pad = app->GetInputDevice().GetControlerVec()[0];
		auto key = app->GetInputDevice().GetKeyState();

		return (pad.wPressedButtons & XINPUT_GAMEPAD_A) || key.m_bPressedKeyTbl[VK_SPACE];
	}

	// Drawコンポーネントの初期化
	void Player::InitDrawComp()
	{
		m_ptrDraw = AddComponent<PNTDXModelDraw>();
		m_ptrDraw->SetMultiMeshResource(L"Ninjaneko_Anime");
		m_ptrDraw->AddAnimation(L"Ninjaneko_Anime", 0, 30, true);
		m_ptrDraw->ChangeCurrentAnimation(L"Ninjaneko_Anime");

		// 影付け
		auto shadowComp = AddComponent<Shadowmap>();
		shadowComp->SetMultiMeshResource(L"Ninjaneko_Anime");

		Mat4x4 span, mT, mR;
		span.scale(Vec3(0.5f));
		mT.translation(Vec3(0.0f, -COLL_RADIUS, 0.0f));
		Quat q; q.rotationX(-XM_PIDIV2);
		mR.rotation(q);
		span *= mT;
		span *= mR;
		m_ptrDraw->SetMeshToTransformMatrix(span);
		shadowComp->SetMeshToTransformMatrix(span);        // 影にも同じ補正

	}

	// Transformコンポーネントの初期化
	void Player::InitTransComp()
	{
		Vec3 pos = Vec3(0.0f, 0.0f, 0.0f);
		Vec3 rot(XM_PIDIV2, 0.0f, 0.0f);

		m_transComp = GetComponent<Transform>();
		m_transComp->SetPosition(pos);
		m_transComp->SetScale(Vec3(m_scale));
		m_transComp->SetRotation(rot);
	}

	void Player::InitController()
	{
		CharacterController::Settings settings;
		settings.radius = COLL_RADIUS * m_scale;                         // 半径(0.3)
		settings.length = (COLL_LENGTH + COLL_RADIUS * 2.0f) * m_scale;  // 全長(1.2)。両端の丸い部分を含む
		settings.isLying = true;                                         // 見た目に合わせて横に寝かせる

		m_controller = AddComponent<CharacterController>();
		if (!m_controller->Initialize(settings))
		{
			throw BaseException(
				L"JoltのPhysicsSystemがありません。GameStageでJoltManager::Initializeを先に呼んでください",
				L"m_controller->Initialize()",
				L"Player::InitController()"
			);
		}
	}

	// ダッシュ操作がされているか
	bool Player::GetIsDashPressed()
	{
		auto& app = App::GetApp();
		auto pad = app->GetInputDevice().GetControlerVec()[0];
		auto key = app->GetInputDevice().GetKeyState();

		return key.m_bPushKeyTbl[VK_LSHIFT] || (pad.wButtons & XINPUT_GAMEPAD_X) != 0;
	}

	// アイテム使用の操作がされたか
	bool Player::GetIsItemPressed()
	{
		auto& app = App::GetApp();
		auto pad = app->GetInputDevice().GetControlerVec()[0];
		auto key = app->GetInputDevice().GetKeyState();

		bool isPadY = (pad.wPressedButtons & XINPUT_GAMEPAD_Y) != 0;
		if (GetCanSilentKill())
		{
			isPadY = false;
		}

		return isPadY || key.m_bPressedKeyTbl['E'];
	}

	// 選んでいるアイテムを使う
	void Player::UseItem()
	{
		// クールタイム中は使えない
		if (m_itemCoolTime > 0.0f)
		{
			return;
		}

		bool isUsed = false;
		switch (m_currentItem)
		{
		case ItemType::Churu:
			isUsed = ThrowChuru();
			break;
		case ItemType::None:
		default:
			break;
		}

		// 実際に使えたときだけ、クールタイムを始める
		if (isUsed)
		{
			m_itemCoolTime = ITEM_COOL_TIME;
		}
	}
	// チュールを投げる
	bool Player::ThrowChuru()
	{
		// 消えたチュールを記録から外す
		m_thrownChurus.erase(
			std::remove_if(m_thrownChurus.begin(), m_thrownChurus.end(),
				[](const std::weak_ptr<Churu>& churu) { return churu.expired(); }),
			m_thrownChurus.end());

		// 上限に達していたらいちばん古いチュールを消して場所を空ける
		while ((int)m_thrownChurus.size() >= MAX_CHURU)
		{
			if (auto oldest = m_thrownChurus.front().lock())
			{
				GetStage()->RemoveGameObject<Churu>(oldest);
			}
			m_thrownChurus.pop_front();
		}

		// プレイヤーの向き
		Vec3 forward(-sinf(m_angleY), 0.0f, -cosf(m_angleY));

		const Vec3 churuScale(0.3f);
		float churuRadius = churuScale.x * 0.5f;

		// 手元から投げ出す。手元までの間に壁があれば、その手前から出す
		Vec3 center = m_transComp->GetPosition();
		Vec3 offset = forward * 0.8f + Vec3(0.0f, 0.2f, 0.0f);
		float offsetLength = offset.length();
		Vec3 offsetDir = offset.normalize();
		float dis = JoltStatic::GetSphereCastDistance(center, offsetDir, offsetLength, churuRadius);
		Vec3 spawnPos = center + offsetDir * dis;

		auto churu = GetStage()->AddGameObject<Churu>(churuScale, Vec3(0.0f), spawnPos);
		churu->Throw(forward * m_throwSpeed + Vec3(0.0f, m_throwUpSpeed, 0.0f));

		m_thrownChurus.push_back(churu);

		return true;
	}

	// プレイヤーが影の中にいるか判定
	bool Player::GetIsInShadow()
	{
		// 影を作るのと同じライトの向きを使う
		Vec3 lightDir = OnGetDrawLight().m_Directional;
		Vec3 toLight = lightDir * -1.0f; // 光の来る方向
		toLight = toLight.normalize();

		const float rayLength = 100.0f;
		float dis = JoltStatic::GetSphereCastDistance(m_transComp->GetPosition(), toLight, rayLength, 0.05f);

		// 途中で何かに当たったら影の中
		return dis < rayLength;
	}


	// 敵がチュールに夢中か
	bool Player::GetIsEnemyDistracted(const std::shared_ptr<Enemy>& enemy) const
	{
		return enemy->GetChuru();
	}

	// サイレントキルできる敵(チュールに夢中で、近くにいる敵)を探す
	void Player::UpdateSilentKillTarget()
	{
		m_silentKillTarget.reset();

		// キュウリが残っている間は、新しく置けない
		if (!m_cucumber.expired())
		{
			return;
		}

		Vec3 playerPos = m_transComp->GetPosition();
		std::shared_ptr<Enemy> nearest;
		float nearestDis = SILENT_KILL_RANGE;

		for (auto& obj : GetStage()->GetGameObjectVec())
		{
			if (!obj->FindTag(L"Enemy"))
			{
				continue;
			}

			auto enemy = dynamic_pointer_cast<Enemy>(obj);
			if (!enemy || !GetIsEnemyDistracted(enemy))
			{
				continue;
			}

			Vec3 diff = enemy->GetComponent<Transform>()->GetPosition() - playerPos;
			diff.y = 0.0f;
			float dis = diff.length();
			if (dis <= nearestDis)
			{
				nearestDis = dis;
				nearest = enemy;
			}
		}

		m_silentKillTarget = nearest;
	}

	// サイレントキルの操作がされたか(パッド:A / キーボード:F)
	bool Player::GetIsSilentKillPressed()
	{
		auto& app = App::GetApp();
		auto pad = app->GetInputDevice().GetControlerVec()[0];
		auto key = app->GetInputDevice().GetKeyState();

		return (pad.wPressedButtons & XINPUT_GAMEPAD_Y) != 0 || key.m_bPressedKeyTbl['F'];
	}

	// 敵の後ろにキュウリを置く
	bool Player::PlaceCucumber(const std::shared_ptr<Enemy>& enemy)
	{
		const Vec3 cucumberScale(0.5f, 0.5f, 0.5f);
		float radius = cucumberScale.x * 0.5f;

		// 敵の向いている方向(Transformの向き)と反対 = 後ろ
		Vec3 forward = enemy->GetComponent<Transform>()->GetForward();
		forward.y = 0.0f;
		if (forward.length() < 0.01f)
		{
			return false;
		}
		Vec3 backDir = forward.normalize() * -1.0f;

		// 敵の真後ろへ。壁があれば、その手前まで
		Vec3 enemyPos = enemy->GetComponent<Transform>()->GetPosition();
		float backDis = JoltStatic::GetSphereCastDistance(enemyPos, backDir, CUCUMBER_BEHIND_DISTANCE, radius);
		if (backDis < CUCUMBER_MIN_DISTANCE)
		{
			return false; // 後ろがほとんど壁で置けない
		}
		Vec3 backPos = enemyPos + backDir * backDis;

		// 床の高さに合わせる(少し上から真下へ)
		const float castUp = -0.5f;
		const float castDown = 3.0f;
		Vec3 start = backPos + Vec3(0.0f, castUp, 0.0f);
		float downDis = JoltStatic::GetSphereCastDistance(start, Vec3(0.0f, -1.0f, 0.0f), castDown, radius);
		if (downDis >= castDown)
		{
			return false; // 後ろに床が無い
		}
		Vec3 pos = start + Vec3(0.0f, -downDis, 0.0f);

		float yaw = atan2f(forward.x, forward.z);
		auto cucumber = GetStage()->AddGameObject<Cucumber>(cucumberScale, Vec3(0.0f, yaw, 0.0f), pos);
		m_cucumber = cucumber;
		return true;
	}

	// 指定した番号のステージファイルがあるか
	bool Player::GetIsStageFileExist(int stageNumber)
	{
		auto path = App::GetApp()->GetDataDirWString() + L"Stages\\stage_" + to_wstring(stageNumber) + L".stg";
		ifstream ifs(path, std::ios::binary);
		return !ifs.fail();
	}

	//入力された移動操作のベクトルを返す関数
	Vec3 Player::InputVec()
	{
		//各種入力機器と経過時間の取得
		auto& app = App::GetApp();
		auto device = app->GetInputDevice();
		auto pad = device.GetControlerVec()[0];
		auto keyState = device.GetKeyState();
		float delta = app->GetElapsedTime();

		Vec3 v = Vec3(0);
		//X方向の操作
		v.x = pad.fThumbLX;
		if (keyState.m_bPushKeyTbl['A'])
		{
			v.x = -1.0f;
		}
		if (keyState.m_bPushKeyTbl['D'])
		{
			v.x = 1.0f;
		}
		//Z方向の操作
		v.z = pad.fThumbLY;
		if (keyState.m_bPushKeyTbl['W'])
		{
			v.z = 1.0f;
		}
		if (keyState.m_bPushKeyTbl['S'])
		{
			v.z = -1.0f;
		}
		//大きさの調整
		if (v.length() > 1.0f)
		{
			v = v.normalize();
		}

		return v;
	}

	// m_velocityXZの更新
	void Player::VelocityXZUpdate(const Vec3& input)
	{
		float delta = App::GetApp()->GetElapsedTime();

		// ダッシュ中は、最高速と加速を倍率ぶん上げる(最高速に達するまでの時間は変わらない)
		float speed = m_isDash ? m_speed * m_dashRate : m_speed;

		//入力がないときにVelocityを減少させる
		if (input.length() < 0.1f)
		{
			//空中では慣性を残す(地上は今まで通り)
			float drag = m_isGround ? 0.9f : 0.99f;
			m_velocityXZ.x *= drag;
			m_velocityXZ.z *= drag;
		}
		else
		{
			//加速度
			float Acceleration = 10.0f;

			//空中では加速度を下げる
			if (!m_isGround)
			{
				Acceleration *= m_airControl;
			}
			//入力をもとに速度を加算
			m_velocityXZ.x += (input.x * cosf(m_cameraAngleY) - input.z * sinf(m_cameraAngleY)) * delta * Acceleration * speed;
			m_velocityXZ.z += (input.x * sinf(m_cameraAngleY) + input.z * cosf(m_cameraAngleY)) * delta * Acceleration * speed;

			//最大速度の設定
			float maxSpeed = m_isGround ? speed * input.length() : speed;
			if (m_velocityXZ.length() > maxSpeed)
			{
				m_velocityXZ = m_velocityXZ.normalize() * maxSpeed;
			}
		}
	}

	// m_velocityYの更新
	void Player::VelocityYUpdate(bool isJump)
	{
		auto delta = App::GetApp()->GetElapsedTime();

		//接地中は落下速度を溜めない
		if (m_isGround)
		{
			m_velocityY = 0.0f;
		}
		//常に重力加速度がかかっている
		m_velocityY += -9.8f * delta;

		//ジャンプは接地中だけ
		if (isJump && m_isGround)
		{
			m_velocityY = 10.0f;// 7.5f;
			SoundManager::Instance().PlaySE(L"SE_Jump", false);
		}
	}

	bool Player::NormalMove()
	{
		float delta = App::GetApp()->GetElapsedTime();

		auto camera = GetStage()->GetView()->GetTargetCamera();
		Vec3 camForward = camera->GetAt() - camera->GetEye();
		camForward.y = 0.0f;   // 水平方向だけ見る
		if (camForward.length() > 0.001f)
		{
			m_cameraAngleY = atan2f(-camForward.x, camForward.z);
		}

		// エディターなどでTransformが直接動かされていたら、Joltのキャラクターもそこへ移す
		if (m_controller->SyncFromTransform())
		{
			m_velocityXZ = Vec3(0.0f);
			m_velocityY = 0.0f;
		}

		// 地面に触れているか
		m_isGround = m_controller->GetIsOnGround();
		if (m_isGround)
		{
			m_isDash = GetIsDashPressed();
		}

		//移動の処理
		auto inputVec = InputVec();
		VelocityXZUpdate(inputVec);
		VelocityYUpdate(IsJampPressed());

		// プレイヤーの方向
		if (inputVec.length() > 0.1f)
		{
			m_angleY = atan2f(-(inputVec.x * sinf(m_cameraAngleY) + inputVec.z * cosf(m_cameraAngleY)), (inputVec.x * cosf(m_cameraAngleY) - inputVec.z * sinf(m_cameraAngleY))) - XM_PIDIV2;
		}

		// Jolt側で壁・床にぶつかりながら動かす
		Vec3 prevPos = m_transComp->GetPosition();
		m_controller->SetLinearVelocity(Vec3(m_velocityXZ.x, m_velocityY, m_velocityXZ.z));
		m_controller->SetAngleY(m_angleY);
		m_controller->Move(delta);

		// ジャンプの上昇制限処理
		Vec3 movedPos = m_transComp->GetPosition();
		if (m_velocityY > 0.0f && (movedPos.y - prevPos.y) < m_velocityY * delta * 0.5f)
		{
			m_velocityY = 0.0f;
		}

		//プレイヤーの向きを変更
		m_transComp->SetRotation(Vec3(XM_PIDIV2, m_angleY, 0.0f));
		return false;
	}

	// プレイヤーのアップデートを一時的に止める処理
	void Player::SetPlayerUpdateActive(bool isActive)
	{
		SetUpdateActive(isActive);
	}
}
//end basecross

