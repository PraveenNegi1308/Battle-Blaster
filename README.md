# Battle-Blaster
3D tank shooting game developed using Unreal Engine 5 and C++.

<img width="1092" height="470" alt="BB Level1" src="https://github.com/user-attachments/assets/8420e8ca-d69d-430c-ba20-37590cba5ce1" />
## ゲーム概要 | Game Overview

Unreal Engine 5とC++を使用して制作した
3Dタンクシューティングゲームです。

プレイヤーは戦車を操作し、敵の攻撃を避けながら、
すべての敵タワーを破壊することを目指します。

A 3D tank shooting game developed using Unreal Engine 5
and C++. Players control a tank and aim to destroy
all enemy towers.

## 使用技術 | Technologies

- Unreal Engine 5.6
- C++
- Blueprint
- Visual Studio 2022
- Enhanced Input
- Git / GitHub

## 実装した主な機能 | Main Features

- 戦車の移動・旋回処理 (Tank Movement)
- 射撃システム (Shooting System)
- 敵タワーの攻撃処理 (Enemy Tower AI)
- 当たり判定・ダメージ処理 (Collision and Damage)
- Enhanced Inputによる操作制御 (Input System)
- ゲームの勝敗判定 (Win/Lose Conditions)
- UI・メッセージ表示 (UI Management)
- パーティクルエフェクト (Particle Effects)
## クラス設計・プログラム構成 | C++ Architecture
### クラス構成図 | Architecture Diagram

```mermaid
graph TD
   BasePawn[ABasePawn] -->|Parent Class| Tank[ATank]
BasePawn -->|Parent Class| Tower[ATower]

    Tank -->|Fire| Projectile[AProjectile]
    Tower -->|Fire| Projectile

    Projectile -->|Damage Event| Health[UHealthcomp]

    Health -->|ActorDied| GameMode[ABattleBlasterGameMode]

    GameMode -->|Level Control| GameInstance[UBattleBlasterGameInstance]

    GameMode -->|UI Update| ScreenMessage[UScreenMessage]

    style BasePawn fill:#374151,color:#fff
    style Tank fill:#2563eb,color:#fff
    style Tower fill:#b45309,color:#fff
    style Projectile fill:#7c3aed,color:#fff
    style Health fill:#dc2626,color:#fff
    style GameMode fill:#15803d,color:#fff
    style GameInstance fill:#374151,color:#fff
    style ScreenMessage fill:#374151,color:#fff
```

各クラスの役割を分け、継承やコンポーネントを活用した
ゲームシステムを構築しました。

| クラス名 | 主な役割 |
|---|---|
| ABasePawn | 戦車と敵タワーの共通処理・射撃・砲塔の回転 |
| ATank | プレイヤー操作・移動・旋回・カメラ制御 |
| ATower | 敵の距離判定・自動照準・自動攻撃 |
| AProjectile | 弾丸の移動・当たり判定・ダメージ処理 |
| UHealthcomp | HP管理・ダメージイベント・死亡通知 |
| ABattleBlasterGameMode | カウントダウン・勝敗判定・敵の数の管理 |
| UBattleBlasterGameInstance | レベル遷移・リスタート処理 |
| UScreenMessage | ゲーム内メッセージの表示・更新 |

### 活用したプログラミング技術

- クラスの継承 (Inheritance)
- ポリモーフィズム (Polymorphism)
- コンポーネント設計 (Component-based Design)
- イベント処理 (Event Handling)
- タイマー処理 (Timer Management)
- キャスト処理 (Casting)
- C++とBlueprintの連携

### ソースコード | Source Code

[View C++ Source Code](./Source/BattleBlaster)

## 工夫した点 | Technical Highlights

C++を使用してゲームシステムを実装し、
Blueprintと組み合わせることで、
Unreal Engineでのゲーム開発への理解を深めました。

## 制作について | Development

学習用教材をベースに制作し、
C++によるゲームシステムの実装を学びました。

### 学習内容・制作経験

学習用教材をベースに、Unreal Engine 5とC++を使用したゲーム制作に取り組みました。

制作を通して、クラスの継承、コンポーネント設計、敵の攻撃処理、ダメージ処理、ゲームの進行管理などについて学びました。

また、コンパイルエラーや実行時の問題を調査・修正し、デバッグや問題解決の経験を積みました。

## ゲーム画面 | Screenshots
<img width="1015" height="462" alt="BB level2" src="https://github.com/user-attachments/assets/fc29a27b-9804-4e34-bfa7-8414f3507589" />
<img width="1086" height="476" alt="BB level3" src="https://github.com/user-attachments/assets/5221a257-884d-45dd-900c-36bb4dd792c7" />

## ポートフォリオ | Portfolio

https://praveennegi1308.carrd.co/

## 制作者 | Developer

Praveen Negi

Game Programmer
Unity / C# / Unreal Engine / C++
