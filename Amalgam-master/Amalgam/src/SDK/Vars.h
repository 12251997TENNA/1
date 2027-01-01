#pragma once
#include "../SDK/Definitions/Types.h"
#include "../Utils/Macros/Macros.h"
#include <windows.h>
#include <typeinfo>

#define DEFAULT_BIND -1

template <class T>
class ConfigVar;

class BaseVar
{
public:
	std::vector<const char*> m_vNames;
	int m_iFlags = 0;
	union {
		int i = 0;
		float f;
	} m_unMin;
	union {
		int i = 0;
		float f;
	} m_unMax;
	union {
		int i = 0;
		float f;
	} m_unStep;
	std::vector<const char*> m_vValues = {};
	const char* m_sExtra = nullptr;

protected:
	std::string m_sName;
	const char* m_sSection;

public:
	constexpr const char* Name() const
	{
		return m_sName.c_str();
	}
	constexpr const char* Section() const
	{
		return m_sSection;
	}

public:
	size_t m_iType;

	template <class T>
	inline ConfigVar<T>* As()
	{
		if (typeid(T).hash_code() != m_iType)
			return nullptr;

		return reinterpret_cast<ConfigVar<T>*>(this);
	}
};

namespace G
{
	inline std::vector<BaseVar*> Vars = {};
};

template <class T>
class ConfigVar : public BaseVar
{
public:
	T Value;
	T Default;
	std::unordered_map<int, T> Map = {};

	ConfigVar(T tValue, std::vector<const char*> vNames, const char* sName, const char* sSection, int iFlags = 0, std::vector<const char*> vValues = {}, const char* sNone = nullptr)
	{
		Value = Default = Map[DEFAULT_BIND] = tValue;
		m_iType = typeid(T).hash_code();

		m_vNames = vNames;
		m_sName = std::string(sName).replace(strlen(sName) - 1, 1, "");
		m_sSection = sSection;

		m_iFlags = iFlags;
		m_vValues = vValues;
		m_sExtra = sNone;

		G::Vars.push_back(this);
	}
	ConfigVar(T tValue, std::vector<const char*> vNames, const char* sName, const char* sSection, int iFlags, int iMin, int iMax, int iStep = 1, const char* sFormat = "%i")
	{
		Value = Default = Map[DEFAULT_BIND] = tValue;
		m_iType = typeid(T).hash_code();

		m_vNames = vNames;
		m_sName = std::string(sName).replace(strlen(sName) - 1, 1, "");
		m_sSection = sSection;

		m_iFlags = iFlags;
		m_unMin.i = iMin;
		m_unMax.i = iMax;
		m_unStep.i = iStep;
		m_sExtra = sFormat;

		G::Vars.push_back(this);
	}
	ConfigVar(T tValue, std::vector<const char*> vNames, const char* sName, const char* sSection, int iFlags, float flMin, float flMax, float flStep = 1.f, const char* sFormat = "%g")
	{
		Value = Default = Map[DEFAULT_BIND] = tValue;
		m_iType = typeid(T).hash_code();

		m_vNames = vNames;
		m_sName = std::string(sName).replace(strlen(sName) - 1, 1, "");
		m_sSection = sSection;

		m_iFlags = iFlags;
		m_unMin.f = flMin;
		m_unMax.f = flMax;
		m_unStep.f = flStep;
		m_sExtra = sFormat;

		G::Vars.push_back(this);
	}

	inline T& operator[](int i)
	{
		return Map[i];
	}
	inline bool contains(int i) const
	{
		return Map.contains(i);
	}
};

#define NAMESPACE_BEGIN(name, ...) \
	namespace name { \
		constexpr inline const char* Section() { return !std::string(#__VA_ARGS__).empty() ? ""#__VA_ARGS__ : #name; }
#define NAMESPACE_END(name) \
	}

#define CVar(name, title, value, ...) \
	constexpr inline const char* name##_() { return __FUNCTION__; } \
	inline ConfigVar<decltype(value)> name = { value, { title }, name##_(), Section(), __VA_ARGS__ }
#define CVarValues(name, title, value, flags, none, ...) \
	constexpr inline const char* name##_() { return __FUNCTION__; } \
	inline ConfigVar<decltype(value)> name = { value, { title }, name##_(), Section(), flags, { __VA_ARGS__ }, none }
#define Enum(name, ...) \
	namespace name##Enum { enum name##Enum { __VA_ARGS__ }; }
#define CVarEnum(name, title, value, flags, none, values, ...) \
	CVarValues(name, title, value, flags, none, values); \
	Enum(name, __VA_ARGS__);

#define NONE 0
#define VISUAL (1 << 31)
#define NOSAVE (1 << 30)
#define NOBIND (1 << 29)
#define DEBUGVAR (1 << 28)

// flags to be automatically used in widgets. keep these as the same values as the flags in components, do not include visual flags
#define SLIDER_CLAMP (1 << 2)
#define SLIDER_MIN (1 << 3)
#define SLIDER_MAX (1 << 4)
#define SLIDER_PRECISION (1 << 5)
#define SLIDER_NOAUTOUPDATE (1 << 6)
#define DROPDOWN_MULTI (1 << 2)
#define DROPDOWN_MODIFIABLE (1 << 3)
#define DROPDOWN_NOSANITIZATION (1 << 4)
#define DROPDOWN_CUSTOM (1 << 2)
#define DROPDOWN_AUTOUPDATE (1 << 3)

NAMESPACE_BEGIN(Vars)
	NAMESPACE_BEGIN(Menu)
		CVar(CheatTitle, "客户端标题", std::string("Amalgam"), VISUAL | DROPDOWN_AUTOUPDATE);
		CVar(CheatTag, "客户端标签", std::string("[Amalgam]"), VISUAL);
		CVar(PrimaryKey, "主菜单按键", VK_INSERT, NOBIND);
		CVar(SecondaryKey, "次级按键", VK_F3, NOBIND);

		CVar(BindWindow, "绑定窗口", true);
		CVar(BindWindowTitle, "绑定窗口标题", true);
		CVar(MenuShowsBinds, "菜单显示按键绑定", false, NOBIND);

		CVarEnum(Indicators, "状态指示器", 0b00000, VISUAL | DROPDOWN_MULTI, nullptr,
			VA_LIST("Tick数", "暴击辅助", "观战者", "延迟", "状态", "种子预测"),
			Ticks = 1 << 0, CritHack = 1 << 1, Spectators = 1 << 2, Ping = 1 << 3, Conditions = 1 << 4, SeedPrediction = 1 << 5);

		CVar(BindsDisplay, "按键绑定显示", DragBox_t(100, 100), VISUAL | NOBIND);
		CVar(TicksDisplay, "Tick显示", DragBox_t(), VISUAL | NOBIND);
		CVar(CritsDisplay, "暴击显示", DragBox_t(), VISUAL | NOBIND);
		CVar(SpectatorsDisplay, "观战者显示", DragBox_t(), VISUAL | NOBIND);
		CVar(PingDisplay, "延迟显示", DragBox_t(), VISUAL | NOBIND);
		CVar(ConditionsDisplay, "状态显示", DragBox_t(), VISUAL | NOBIND);
		CVar(SeedPredictionDisplay, "种子预测显示", DragBox_t(), VISUAL | NOBIND);

		CVar(Scale, "缩放", 1.f, NOBIND | SLIDER_MIN | SLIDER_PRECISION | SLIDER_NOAUTOUPDATE, 0.75f, 2.f, 0.25f);
		CVar(CheapText, "低开销文字", false, NOBIND);

		NAMESPACE_BEGIN(Theme)
			CVar(Accent, "强调色", Color_t(175, 150, 255, 255), VISUAL);
			CVar(Background, "背景颜色", Color_t(0, 0, 0, 250), VISUAL);
			CVar(Active, "启用颜色", Color_t(255, 255, 255, 255), VISUAL);
			CVar(Inactive, "未启用颜色", Color_t(150, 150, 150, 255), VISUAL);
		NAMESPACE_END(Theme)
	NAMESPACE_END(Menu)

	NAMESPACE_BEGIN(Colors)
		CVar(IndicatorGood, "Indicator good", Color_t(0, 255, 100, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorMid, "Indicator mid", Color_t(255, 200, 0, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorBad, "Indicator bad", Color_t(255, 0, 0, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorMisc, "Indicator misc", Color_t(75, 175, 255, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorTextGood, "Indicator text good", Color_t(150, 255, 150, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorTextMid, "Indicator text mid", Color_t(255, 200, 0, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorTextBad, "Indicator text bad", Color_t(255, 150, 150, 255), NOSAVE | DEBUGVAR);
		CVar(IndicatorTextMisc, "Indicator text misc", Color_t(100, 255, 255, 255), NOSAVE | DEBUGVAR);

		CVar(Local, "本地玩家颜色", Color_t(255, 255, 255), VISUAL);
		CVar(FOVCircle, "视野角圆圈颜色", Color_t(255, 255, 255, 100), VISUAL);
		CVar(SpellFootstep, "法术脚印颜色", Color_t(255, 255, 255, 255), VISUAL);

		CVar(WorldModulation, VA_LIST("世界调色", "世界调色颜色"), Color_t(255, 255, 255, 255), VISUAL);
		CVar(SkyModulation, VA_LIST("天空调色", "天空调色颜色"), Color_t(255, 255, 255, 255), VISUAL);
		CVar(PropModulation, VA_LIST("模型调色", "模型调色颜色"), Color_t(255, 255, 255, 255), VISUAL);
		CVar(ParticleModulation, VA_LIST("粒子调色", "粒子调色颜色"), Color_t(255, 255, 255, 255), VISUAL);
		CVar(FogModulation, VA_LIST("雾效调色", "雾效调色颜色"), Color_t(255, 255, 255, 255), VISUAL);

		CVar(Line, "线条颜色", Color_t(255, 255, 255, 255), VISUAL);
		CVar(LineIgnoreZ, "Line ignore Z color", Color_t(255, 255, 255, 0), VISUAL);

		CVar(BoneHitboxEdge, "Bone hitbox edge color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(BoneHitboxEdgeIgnoreZ, "Bone hitbox edge ignore Z color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(BoneHitboxFace, "Bone hitbox face color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(BoneHitboxFaceIgnoreZ, "Bone hitbox face ignore Z color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(TargetHitboxEdge, "Target hitbox edge color", Color_t(255, 150, 150, 255), VISUAL);
		CVar(TargetHitboxEdgeIgnoreZ, "Target hitbox edge ignore Z color", Color_t(255, 150, 150, 0), VISUAL);
		CVar(TargetHitboxFace, "Target hitbox face color", Color_t(255, 150, 150, 0), VISUAL);
		CVar(TargetHitboxFaceIgnoreZ, "Target hitbox face ignore Z color", Color_t(255, 150, 150, 0), VISUAL);
		CVar(BoundHitboxEdge, "Bound hitbox edge color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(BoundHitboxEdgeIgnoreZ, "Bound hitbox edge ignore Z color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(BoundHitboxFace, "Bound hitbox face color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(BoundHitboxFaceIgnoreZ, "Bound hitbox face ignore Z color", Color_t(255, 255, 255, 0), VISUAL);

		CVar(PlayerPath, "Player path color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(PlayerPathIgnoreZ, "Player path ignore Z color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(ProjectilePath, "Projectile path color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(ProjectilePathIgnoreZ, "Projectile path ignore Z color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(TrajectoryPath, "Trajectory path color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(TrajectoryPathIgnoreZ, "Trajectory path ignore Z color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(ShotPath, "Shot path color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(ShotPathIgnoreZ, "Shot path ignore Z color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(SplashRadius, "Splash radius color", Color_t(255, 255, 255, 0), VISUAL);
		CVar(SplashRadiusIgnoreZ, "Splash radius ignore Z color", Color_t(255, 255, 255, 255), VISUAL);
		CVar(RealPath, "Real path color", Color_t(255, 255, 255, 0), NOSAVE | DEBUGVAR);
		CVar(RealPathIgnoreZ, "Real path ignore Z color", Color_t(255, 255, 255, 255), NOSAVE | DEBUGVAR);
	NAMESPACE_END(Colors)

	NAMESPACE_BEGIN(Aimbot)
		NAMESPACE_BEGIN(General, Aimbot)
			CVarEnum(AimType, "瞄准类型", 0, NONE, nullptr,
				VA_LIST("关闭", "普通", "平滑", "静默", "锁定", "辅助式"),
				Off, Plain, Smooth, Silent, Locking, Assistive);
			CVarEnum(TargetSelection, "目标选择", 0, NONE, nullptr,
				VA_LIST("视野角", "距离", "Hybrid"),
				FOV, Distance, Hybrid);
			CVarEnum(Target, "目标", 0b0000001, DROPDOWN_MULTI, nullptr,
				VA_LIST("玩家", "哨戒枪", "补给器", "传送器", "黏弹", "NPC", "炸弹"),
				Players = 1 << 0, Sentry = 1 << 1, Dispenser = 1 << 2, Teleporter = 1 << 3, Stickies = 1 << 4, NPCs = 1 << 5, Bombs = 1 << 6,
				All = Players | Sentry | Dispenser | Teleporter | Stickies | NPCs | Bombs, Building = Sentry | Dispenser | Teleporter);
			CVarEnum(Ignore, "忽略", 0b00000001000, DROPDOWN_MULTI, nullptr,
				VA_LIST("好友", "队伍", "未优先", "无敌", "隐身", "未模拟", "死亡之铃", "Vaccinator", "已伪装", "正在嘲讽", "队伍"),
				Friends = 1 << 0, Party = 1 << 1, Unprioritized = 1 << 2, Invulnerable = 1 << 3, Invisible = 1 << 4, Unsimulated = 1 << 5, DeadRinger = 1 << 6, Vaccinator = 1 << 7, Disguised = 1 << 8, Taunting = 1 << 9, Team = 1 << 10);
			CVar(AimFOV, "瞄准视野角", 180.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 180.f);
			CVar(MaxTargets, "最大目标数", 2, SLIDER_MIN, 1, 6);
			CVar(IgnoreInvisible, "忽略隐身", 50.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 10.f, "%g%%");
			CVar(AssistStrength, "辅助强度", 25.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 1.f, "%g%%");
			CVar(TickTolerance, "Tick容差", 4, SLIDER_CLAMP, 0, 21);
			CVar(AutoShoot, "自动射击", true);
			CVar(FOVCircle, "视野角圆圈", true, VISUAL);
			CVar(LeadAndRestrict, "预判与限制", false, VISUAL);
			CVar(NoSpread, "无散布", false);

			CVarEnum(AimHoldsFire, "Aim holds fire", 2, NOSAVE | DEBUGVAR, nullptr,
				VA_LIST("否", "仅机枪", "始终"),
				False, MinigunOnly, Always);
			CVar(NoSpreadOffset, "No spread offset", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -1.f, 1.f, 0.1f);
			CVar(NoSpreadAverage, "No spread average", 5, NOSAVE | DEBUGVAR | SLIDER_MIN, 1, 25);
			CVar(NoSpreadInterval, "No spread interval", 0.1f, NOSAVE | DEBUGVAR | SLIDER_MIN, 0.05f, 5.f, 0.1f, "%gs");
			CVar(NoSpreadBackupInterval, "No spread backup interval", 2.f, NOSAVE | DEBUGVAR | SLIDER_MIN, 2.f, 10.f, 0.1f, "%gs");
		NAMESPACE_END(Global)

		NAMESPACE_BEGIN(Hitscan)
			CVarEnum(Hitboxes, VA_LIST("命中箱", "Hitscan hitboxes"), 0b000111, DROPDOWN_MULTI, nullptr,
				VA_LIST("头部", "身体", "骨盆", "手臂", "腿部", "##Divider", "可致命时瞄准身体", "仅爆头"),
				Head = 1 << 0, Body = 1 << 1, Pelvis = 1 << 2, Arms = 1 << 3, Legs = 1 << 4, BodyaimIfLethal = 1 << 5, HeadshotOnly = 1 << 6);
			CVarValues(MultipointHitboxes, "多点命中箱", 0b00000, DROPDOWN_MULTI, "全部",
				VA_LIST("头部", "身体", "骨盆", "手臂", "腿部"));
			CVarEnum(Modifiers, VA_LIST("修正项", "Hitscan modifiers"), 0b0100000, DROPDOWN_MULTI, nullptr,
				VA_LIST("点射", "等待爆头", "等待蓄力", "仅开镜时", "自动开镜", "自动预热机枪", "灭火队友"),
				Tapfire = 1 << 0, WaitForHeadshot = 1 << 1, WaitForCharge = 1 << 2, ScopedOnly = 1 << 3, AutoScope = 1 << 4, AutoRev = 1 << 5, ExtinguishTeam = 1 << 6);
			CVar(MultipointScale, "Multipoint scale", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 5.f, "%g%%");
			CVar(TapfireDistance, "点射距离", 1000.f, SLIDER_MIN | SLIDER_PRECISION, 250.f, 1000.f, 50.f);

			CVarEnum(PeekCheck, "探身检查", 1, NOSAVE | DEBUGVAR, nullptr,
				VA_LIST("关闭", "Doubletap only", "始终"),
				Off, DoubletapOnly, Always);
			CVar(PeekAmount, "探身幅度", 1, NOSAVE | DEBUGVAR, 0, 5);
			CVar(BoneSizeSubtract, "Bone size subtract", 1.f, NOSAVE | DEBUGVAR | SLIDER_MIN, 0.f, 4.f, 0.25f);
			CVar(BoneSizeMinimumScale, "Bone size minimum scale", 1.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP, 0.f, 1.f, 0.1f);
		NAMESPACE_END(HITSCAN)

		NAMESPACE_BEGIN(Projectile)
			CVarEnum(StrafePrediction, VA_LIST("Predict", "Strafe prediction"), 0b11, DROPDOWN_MULTI, "关闭",
				VA_LIST("空中转向", "地面转向"),
				Air = 1 << 0, Ground = 1 << 1);
			CVarEnum(Hitboxes, VA_LIST("命中箱", "抛射物命中箱"), 0b001111, DROPDOWN_MULTI, nullptr,
				VA_LIST("Auto", "##Divider", "头部", "身体", "脚部", "##Divider", "可致命时瞄准身体", "优先瞄准脚部"),
				Auto = 1 << 0, Head = 1 << 1, Body = 1 << 2, Feet = 1 << 3, BodyaimIfLethal = 1 << 4, PrioritizeFeet = 1 << 5);
			CVarEnum(SplashPrediction, "溅射预测", 0, NONE, nullptr,
				VA_LIST("关闭", "包含", "优先", "仅"),
				Off, Include, Prefer, Only);
			CVarEnum(SplashMode, "溅射模式", 0, NONE, nullptr,
				VA_LIST("Trace", "Face"),
				Trace, Face);
			CVarEnum(AutoDetonate, "自动引爆", 0b00, DROPDOWN_MULTI, "关闭",
				VA_LIST("黏弹", "耀斑", "##Divider", "避免自伤", "忽略隐身"),
				Stickies = 1 << 0, Flares = 1 << 1, PreventSelfDamage = 1 << 2, IgnoreInvisible = 1 << 3);
			CVarEnum(AutoAirblast, "自动压缩气爆", 0b000, DROPDOWN_MULTI, "关闭",
				VA_LIST("启用", "##Divider", "Redirect", "忽略视野角"),
				Enabled = 1 << 0, Redirect = 1 << 1, IgnoreFOV = 1 << 2);
			CVarEnum(Modifiers, VA_LIST("修正项", "Projectile modifiers"), 0b0010, DROPDOWN_MULTI, nullptr,
				VA_LIST("蓄力武器", "取消蓄力", "使用手臂时间", "空中溅射", "Lob angles", "Target dormant"),
				ChargeWeapon = 1 << 0, CancelCharge = 1 << 1, UseArmTime = 1 << 2, AirSplash = 1 << 3, LobAngles = 1 << 4, TargetDormant = 1 << 5);
			CVar(MaxSimulationTime, "最大模拟时间", 1.f, SLIDER_MIN | SLIDER_PRECISION, 0.1f, 2.5f, 0.25f, "%gs");
			CVar(HitChance, "Hit chance", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 10.f, "%g%%");
			CVar(AutodetRadius, "Autodet radius", 90.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 10.f, "%g%%");
			CVar(SplashRadius, "溅射半径", 90.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 10.f, "%g%%");
			CVar(AutoRelease, "自动释放", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 5.f, "%g%%");

			CVar(GroundSamples, "Samples", 33, NOSAVE | DEBUGVAR, 3, 66);
			CVar(GroundStraightFuzzyValue, "Straight fuzzy value", 100.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 500.f, 25.f);
			CVar(GroundLowMinimumSamples, "Low min samples", 16, NOSAVE | DEBUGVAR, 3, 66);
			CVar(GroundHighMinimumSamples, "High min samples", 33, NOSAVE | DEBUGVAR, 3, 66);
			CVar(GroundLowMinimumDistance, "Low min distance", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 2500.f, 100.f);
			CVar(GroundHighMinimumDistance, "High min distance", 1000.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 2500.f, 100.f);
			CVar(GroundMaxChanges, "Max changes", 0, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 5);
			CVar(GroundMaxChangeTime, "Max change time", 0, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 66);

			CVar(AirSamples, "Samples", 33, NOSAVE | DEBUGVAR, 3, 66);
			CVar(AirStraightFuzzyValue, "Straight fuzzy value", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 500.f, 25.f);
			CVar(AirLowMinimumSamples, "Low min samples", 16, NOSAVE | DEBUGVAR, 3, 66);
			CVar(AirHighMinimumSamples, "High min samples", 16, NOSAVE | DEBUGVAR, 3, 66);
			CVar(AirLowMinimumDistance, "Low min distance", 100000.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 2500.f, 100.f);
			CVar(AirHighMinimumDistance, "High min distance", 100000.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 2500.f, 100.f);
			CVar(AirMaxChanges, "Max changes", 2, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 5);
			CVar(AirMaxChangeTime, "Max change time", 16, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 66);

			CVar(VelocityAverageCount, "速度平均采样数", 5, NOSAVE | DEBUGVAR, 1, 10);
			CVar(VerticalShift, "垂直偏移", 5.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f, 0.5f);
			CVar(DragOverride, "阻尼覆盖", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 1.f, 0.01f);
			CVar(TimeOverride, "Time override", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 2.f, 0.01f);
			CVar(LobAnglesUnderpredict, "Lob angles underpredict", true, NOSAVE | DEBUGVAR);
			CVar(HuntsmanLerp, "猎人长弓插值", 50.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 1.f, "%g%%");
			CVar(HuntsmanLerpLow, "Huntsman lerp low", 100.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 100.f, 1.f, "%g%%");
			CVar(HuntsmanAdd, "猎人长弓附加值", 0.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 20.f);
			CVar(HuntsmanAddLow, "Huntsman add low", 0.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 20.f);
			CVar(HuntsmanClamp, "猎人长弓限制", 5.f, NOSAVE | DEBUGVAR | SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 10.f, 0.5f);
			CVar(HuntsmanPullPoint, "Huntsman pull point", false, NOSAVE | DEBUGVAR);
			CVar(HuntsmanPullNoZ, "Pull no Z", false, NOSAVE | DEBUGVAR);

			CVar(SplashAirCount, "Splash air count", 0, NOSAVE | DEBUGVAR | SLIDER_MIN, 0, 10);
			CVar(SplashPointsDirect, "直接溅射采样点", 100, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 400, 5);
			CVar(SplashPointsArc, "弧线溅射采样点", 100, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0, 400, 5);
			CVar(SplashRotateX, "Splash Rx", -1.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, -1.f, 360.f);
			CVar(SplashRotateY, "Splash Ry", -1.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, -1.f, 360.f);
			CVar(SplashDensityDirect, "直接溅射密度", 40.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 100.f, 1.f);
			CVar(SplashDensityArc, "弧线溅射密度", 40.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 100.f, 1.f);
			CVar(SplashSamplesCutoff, "溅射采样截断", 0.0000001f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 0.000001f, 0.00000001f);
			CVar(SplashRestrictDirect, "Splash restrict direct", 100, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 1, 400, 5);
			CVar(SplashRestrictArc, "Splash restrict arc", 5, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 1, 400, 5);
			CVar(SplashRestrictFirst, "Splash restrict first", 25, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 1, 400, 5);
			CVar(DirectTraceInterval, "直接射线间隔", 1, NOSAVE | DEBUGVAR | SLIDER_MIN, 1, 20);
			CVar(SplashTraceInterval, "溅射射线间隔", 10, NOSAVE | DEBUGVAR | SLIDER_MIN, 1, 20);
			CVar(LobTraceInterval, "抛射射线间隔", 20, NOSAVE | DEBUGVAR | SLIDER_MIN, 1, 20);
			CVar(IntervalRetest, "间隔重测", true, NOSAVE | DEBUGVAR);

			CVar(DeltaCount, "Delta计数", 5, NOSAVE | DEBUGVAR, 1, 5);
			CVarEnum(DeltaMode, "Delta模式", 0, NOSAVE | DEBUGVAR, nullptr,
				VA_LIST("Average", "最大值"),
				Average, Max);
			CVarEnum(MovesimFrictionFlags, "移动模拟摩擦标记", 0b01, NOSAVE | DEBUGVAR | DROPDOWN_MULTI, nullptr,
				VA_LIST("奔跑减速", "Calculate increase"),
				RunReduce = 1 << 0, CalculateIncrease = 1 << 1);
		NAMESPACE_END(Projectile)

		NAMESPACE_BEGIN(Melee)
			CVar(AutoBackstab, "自动背刺", true);
			CVar(IgnoreRazorback, "忽略刀枪不入", false);
			CVar(SwingPrediction, "挥击预测", true);
			CVar(WhipTeam, "鞭打队友", false);

			CVar(SwingTicks, "挥击Tick数", 13, NOSAVE | DEBUGVAR | SLIDER_MIN, 0, 14);
			CVar(SwingPredictLag, "Swing predict lag", true, NOSAVE | DEBUGVAR);
			CVarEnum(SwingValidateMode, "挥击验证模式", 0, NOSAVE | DEBUGVAR, nullptr,
				VA_LIST("两者", "挥击", "已模拟"),
				Both, Swing, Simulated);
			CVarEnum(BackstabFlags, "背刺标记", 0b11, NOSAVE | DEBUGVAR | DROPDOWN_MULTI, nullptr,
				VA_LIST("账户延迟", "Double test"),
				AccountPing = 1 << 0, DoubleTest = 1 << 1);
		NAMESPACE_END(Melee)

		NAMESPACE_BEGIN(Healing)
			CVarEnum(HealPriority, "治疗优先级", 0, NONE, nullptr,
				VA_LIST("无", "队伍优先", "好友优先", "仅好友"),
				None, PrioritizeTeam, PrioritizeFriends, FriendsOnly);
			CVarEnum(DangerIgnore, "危险忽略", 0b1000, DROPDOWN_MULTI, nullptr,
				VA_LIST("好友", "队伍", "未优先", "已忽略"),
				Friends = 1 << 0, Party = 1 << 1, Unprioritized = 1 << 2, Ignored = 1 << 3,
				Shared = Friends | Party | Unprioritized);
			CVar(AutoHeal, "自动治疗", false);
			CVar(AutoArrow, "自动弓箭", false);
			CVar(AutoRepair, "自动修理", false);
			CVar(AutoSandvich, "自动三明治", false);
			CVar(AutoVaccinator, "自动疫苗枪", false);
			CVar(ActivateOnVoice, "语音激活", false);

			CVar(AutoVaccinatorBulletScale, "疫苗枪子弹抗性倍率", 100.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 200.f, 10.f, "%g%%");
			CVar(AutoVaccinatorBlastScale, "疫苗枪爆炸抗性倍率", 100.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 200.f, 10.f, "%g%%");
			CVar(AutoVaccinatorFireScale, "疫苗枪火焰抗性倍率", 100.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 200.f, 10.f, "%g%%");
			CVar(AutoVaccinatorFlamethrowerDamageOnly, "疫苗枪仅针对火焰喷射器伤害", false, NOSAVE | DEBUGVAR);
		NAMESPACE_END(Healing)
	NAMESPACE_END(Aimbot)
	
	NAMESPACE_BEGIN(CritHack, Crit Hack)
		CVar(ForceCrits, "强制暴击", false);
		CVar(AvoidRandomCrits, "避免随机暴击", false);
		CVar(AlwaysMeleeCrit, "始终近战暴击", false);
		CVar(CritEffects, "暴击效果", false);
	NAMESPACE_END(CritHack)

	NAMESPACE_BEGIN(Backtrack)
		CVar(Latency, "伪造延迟", 0, SLIDER_CLAMP, 0, 1000, 5);
		CVar(Interp, "伪装插值", 0, SLIDER_CLAMP | SLIDER_PRECISION, 0, 1000, 5);
		CVar(Window, VA_LIST("窗口", "回溯窗口"), 185, SLIDER_CLAMP | SLIDER_PRECISION, 0, 200, 5);
		CVar(PreferOnShot, "Prefer on shot", false);

		CVar(Offset, "偏移", 0, NOSAVE | DEBUGVAR, -1, 1);
	NAMESPACE_END(Backtrack)

	NAMESPACE_BEGIN(Doubletap)
		CVar(Doubletap, "Doubletap", false);
		CVar(Warp, "扭曲", false);
		CVar(RechargeTicks, "Recharge ticks", false);
		CVar(AntiWarp, "防扭曲", true);
		CVar(TickLimit, "Tick limit", 22, SLIDER_CLAMP, 2, 22);
		CVar(WarpRate, "扭曲速率", 22, SLIDER_CLAMP, 2, 22);
		CVar(RechargeLimit, "Recharge limit", 24, SLIDER_MIN, 1, 24);
		CVar(PassiveRecharge, "Passive recharge", 0, SLIDER_CLAMP, 0, 67);
	NAMESPACE_END(DoubleTap)

	NAMESPACE_BEGIN(Fakelag)
		CVarEnum(Fakelag, "假延迟", 0, NONE, nullptr,
			VA_LIST("关闭", "普通", "随机", "自适应"),
			Off, Plain, Random, Adaptive);
		CVarEnum(Options, VA_LIST("选项", "假延迟选项"), 0b000, DROPDOWN_MULTI, nullptr,
			VA_LIST("仅移动时", "起身时", "未在空中"),
			OnlyMoving = 1 << 0, OnUnduck = 1 << 1, NotAirborne = 1 << 2);
		CVar(PlainTicks, "普通Tick", 12, SLIDER_CLAMP, 1, 22);
		CVar(RandomTicks, "随机Tick", IntRange_t(14, 18), SLIDER_CLAMP, 1, 22, 1, "%i - %i");
		CVar(UnchokeOnAttack, "Unchoke on attack", true);
		CVar(RetainBlastJump, "保留爆炸跳", false);

		CVar(RetainSoldierOnly, "仅火箭兵保留爆炸跳", true, NOSAVE | DEBUGVAR);
	NAMESPACE_END(FakeLag)

	NAMESPACE_BEGIN(AutoPeek, Auto Peek)
		CVar(Enabled, VA_LIST("启用", "自动探身"), false);
	NAMESPACE_END(AutoPeek)

	NAMESPACE_BEGIN(Speedhack)
		CVar(Scale, VA_LIST("缩放", "加速倍率"), 1, NONE, 1, 50);
	NAMESPACE_END(Speedhack)

	NAMESPACE_BEGIN(AntiAim, Antiaim)
		CVar(Enabled, VA_LIST("启用", "启用反瞄准"), false);
		CVarEnum(PitchReal, "真实俯仰角", 0, NONE, nullptr,
			VA_LIST("无", "上", "下", "零", "抖动", "反向抖动"),
			None, Up, Down, Zero, Jitter, ReverseJitter);
		CVarEnum(PitchFake, "伪装俯仰角", 0, NONE, nullptr,
			VA_LIST("无", "上", "下", "抖动", "反向抖动"),
			None, Up, Down, Jitter, ReverseJitter);
		Enum(Yaw, Forward, Left, Right, Backwards, Edge, Jitter, Spin);
		CVarValues(YawReal, "真实偏航角", 0, NONE, nullptr,
			"前进", "左侧", "右侧", "后退", "Edge", "抖动", "Spin");
		CVarValues(YawFake, "伪装偏航角", 0, NONE, nullptr,
			"前进", "左侧", "右侧", "后退", "Edge", "抖动", "Spin");
		Enum(YawMode, View, Target);
		CVarValues(RealYawBase, "真实基准", 0, NONE, nullptr,
			"View", "目标");
		CVarValues(FakeYawBase, "伪装基准", 0, NONE, nullptr,
			"View", "目标");
		CVar(RealYawOffset, "真实偏移", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
		CVar(FakeYawOffset, "伪装偏移", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
		CVar(RealYawValue, "真实数值", 90.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
		CVar(FakeYawValue, "伪装数值", -90.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
		CVar(SpinSpeed, "Spin speed", 15.f, SLIDER_PRECISION, -30.f, 30.f);
		CVar(MinWalk, "慢走", true);
		CVar(HidePitchOnShot, "射击时隐藏俯仰角", false);

		CVar(AntiAimLines, "反瞄准线", false, NOSAVE);
	NAMESPACE_END(AntiAim)

	NAMESPACE_BEGIN(Resolver)
		CVar(Enabled, VA_LIST("启用", "启用解析器"), false);
		CVar(AutoResolve, "自动解析", false);
		CVar(AutoResolveCheatersOnly, "仅自动解析作弊者", false);
		CVar(AutoResolveHeadshotOnly, "仅自动解析爆头", false);
		CVar(AutoResolveYawAmount, "自动解析偏航角", 90.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 45.f);
		CVar(AutoResolvePitchAmount, "自动解析俯仰角", 90.f, SLIDER_CLAMP, -180.f, 180.f, 90.f);
		CVar(CycleYaw, "循环偏航角", 0.f, SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 45.f);
		CVar(CyclePitch, "循环俯仰角", 0.f, SLIDER_CLAMP, -180.f, 180.f, 90.f);
		CVar(CycleView, "循环视角", false);
		CVar(CycleMinwalk, "循环慢走", false);
	NAMESPACE_END(Resolver)

	NAMESPACE_BEGIN(ESP)
		CVarValues(ActiveGroups, "Active groups", int(0b11111111111111111111111111111111), VISUAL | DROPDOWN_MULTI | DROPDOWN_NOSANITIZATION, nullptr);
	NAMESPACE_END(ESP)

	NAMESPACE_BEGIN(Visuals)
		NAMESPACE_BEGIN(UI)
			CVarEnum(StreamerMode, "主播模式", 0, VISUAL, nullptr,
				VA_LIST("关闭", "本地", "好友", "队伍", "全部"),
				Off, Local, Friends, Party, All);
			CVarEnum(ChatTags, "聊天标签", 0b000, VISUAL | DROPDOWN_MULTI, nullptr,
				VA_LIST("本地", "好友", "队伍", "已分配"),
				Local = 1 << 0, Friends = 1 << 1, Party = 1 << 2, Assigned = 1 << 3);
			CVar(FieldOfView, "Field of view## FOV", 0.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 160.f, 5.f);
			CVar(ZoomFieldOfView, "Zoomed field of view## Zoomed FOV", 0.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 160.f, 5.f);
			CVar(AspectRatio, "宽高比", 0.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 5.f, 0.05f);
			CVar(RevealScoreboard, "显示记分板", false, VISUAL);
			CVar(ScoreboardUtility, "记分板功能", false);
			CVar(ScoreboardColors, "记分板颜色", false, VISUAL);
			CVar(CleanScreenshots, "截图净化", true);
		NAMESPACE_END(UI)

		NAMESPACE_BEGIN(Thirdperson)
			CVar(Enabled, "第三人称", false, VISUAL);
			CVar(Crosshair, VA_LIST("准星", "第三人称准星"), false, VISUAL);
			CVar(Distance, "第三人称距离", 150.f, VISUAL | SLIDER_PRECISION, 0.f, 400.f, 10.f);
			CVar(Right, "第三人称右移", 0.f, VISUAL | SLIDER_PRECISION, -100.f, 100.f, 5.f);
			CVar(Up, "第三人称上移", 0.f, VISUAL | SLIDER_PRECISION, -100.f, 100.f, 5.f);

			CVar(Scale, "第三人称缩放", true, NOSAVE | DEBUGVAR);
			CVar(Collide, "第三人称碰撞", true, NOSAVE | DEBUGVAR);
		NAMESPACE_END(ThirdPerson)

		NAMESPACE_BEGIN(Removals)
			CVar(Interpolation, VA_LIST("插值", "移除插值"), false);
			CVar(Lerp, VA_LIST("Lerp", "移除插值"), true);
			CVar(Disguises, VA_LIST("伪装", "移除伪装"), false, VISUAL);
			CVar(Taunts, VA_LIST("嘲讽动作", "移除嘲讽动作"), false, VISUAL);
			CVar(Scope, VA_LIST("Scope", "移除瞄准镜"), false, VISUAL);
			CVar(PostProcessing, VA_LIST("后期处理", "移除后期处理"), false, VISUAL);
			CVar(ScreenOverlays, VA_LIST("Screen overlays", "移除屏幕覆盖层"), false, VISUAL);
			CVar(ScreenEffects, VA_LIST("Screen effects", "移除屏幕特效"), false, VISUAL);
			CVar(ViewPunch, VA_LIST("View punch", "移除视角抖动"), false, VISUAL);
			CVar(AngleForcing, VA_LIST("强制角度", "移除角度强制"), false, VISUAL);
			CVar(Ragdolls, VA_LIST("布娃娃模型", "移除布娃娃模型"), false, VISUAL);
			CVar(Gibs, VA_LIST("碎块", "移除碎块"), false, VISUAL);
			CVar(MOTD, VA_LIST("服务器公告", "移除服务器公告"), false, VISUAL);
		NAMESPACE_END(Removals)

		NAMESPACE_BEGIN(Effects)
			CVarValues(BulletTracer, "子弹曳光线", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "无", "强力效果", "扭曲轨迹", "火线狙击枪", "Sniper rail", "Short circuit", "C.A.P.P.E.R", "魔法师电击", "魔法师电击2", "黑墨", "线条", "Line ignore Z", "光束");
			CVarValues(CritTracer, "暴击曳光线", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "无", "强力效果", "扭曲轨迹", "火线狙击枪", "Sniper rail", "Short circuit", "C.A.P.P.E.R", "魔法师电击", "魔法师电击2", "黑墨", "线条", "Line ignore Z", "光束");
			CVarValues(MedigunBeam, "Medigun beam", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "无", "无敌效果", "Dispenser", "传球模式", "炸弹书", "白色", "橙色");
			CVarValues(MedigunCharge, "Medigun charge", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "无", "触电", "万圣节", "Fireball", "传送", "燃烧", "灼热", "紫色能量", "绿色能量", "Nebula", "紫色星星", "绿色星星", "阳光光束", "法术束缚", "Purple sparks", "黄色火花", "绿色电击", "黄色电击", "Plasma", "霜冻", "时间扭曲", "紫色灵魂", "绿色灵魂", "气泡", "Hearts");
			CVarValues(ProjectileTrail, "抛射物轨迹效果", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "无", "Rocket", "暴击", "Energy", "已蓄力", "Ray", "Fireball", "传送", "火焰", "Flame", "火花", "Flare", "轨迹", "生命值", "烟雾", "气泡", "万圣节", "Monoculus", "闪光", "彩虹");
			CVarEnum(SpellFootsteps, "法术脚印", 0, VISUAL, nullptr,
				VA_LIST("关闭", "颜色", "队伍", "万圣节"),
				Off, Color, Team, Halloween);
			CVarEnum(RagdollEffects, "布娃娃效果", 0b000000, VISUAL | DROPDOWN_MULTI, nullptr,
				VA_LIST("燃烧", "触电", "灰烬", "Dissolve", "##Divider", "金色", "Ice"),
				Burning = 1 << 0, Electrocuted = 1 << 1, Ash = 1 << 2, Dissolve = 1 << 3, Gold = 1 << 4, Ice = 1 << 5);
			CVar(DrawIconsThroughWalls, "Draw icons through walls", false, VISUAL);
			CVar(DrawDamageNumbersThroughWalls, "Draw damage numbers through walls", false, VISUAL);
		NAMESPACE_END(Tracers)

		NAMESPACE_BEGIN(Viewmodel)
			CVar(CrosshairAim, "准星瞄准", false, VISUAL);
			CVar(ViewmodelAim, "手持模型瞄准", false, VISUAL);
			CVar(OffsetX, VA_LIST("X轴偏移", "手持模型X轴偏移"), 0.f, VISUAL | SLIDER_PRECISION, -45.f, 45.f, 5.f);
			CVar(OffsetY, VA_LIST("Y轴偏移", "手持模型Y轴偏移"), 0.f, VISUAL | SLIDER_PRECISION, -45.f, 45.f, 5.f);
			CVar(OffsetZ, VA_LIST("Z轴偏移", "手持模型Z轴偏移"), 0.f, VISUAL | SLIDER_PRECISION, -45.f, 45.f, 5.f);
			CVar(Pitch, VA_LIST("俯仰角", "手持模型俯仰角"), 0.f, VISUAL | SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
			CVar(Yaw, VA_LIST("偏航角", "手持模型偏航角"), 0.f, VISUAL | SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
			CVar(Roll, VA_LIST("Roll", "手持模型翻滚角"), 0.f, VISUAL | SLIDER_CLAMP | SLIDER_PRECISION, -180.f, 180.f, 5.f);
			CVar(SwayScale, VA_LIST("摆动倍率", "手持模型摆动倍率"), 0.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 5.f, 0.5f);
			CVar(SwayInterp, VA_LIST("摆动插值", "手持模型摆动插值"), 0.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 1.f, 0.1f);
		NAMESPACE_END(Viewmodel)

		NAMESPACE_BEGIN(World)
			CVarEnum(Modulations, "Modulations", 0b00000, VISUAL | DROPDOWN_MULTI, nullptr,
				VA_LIST("世界", "天空", "模型", "粒子", "雾效"),
				World = 1 << 0, Sky = 1 << 1, Prop = 1 << 2, Particle = 1 << 3, Fog = 1 << 4);
			CVarValues(SkyboxChanger, "天空盒更换", std::string("关闭"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				VA_LIST("关闭"));
			CVarValues(WorldTexture, "世界材质", std::string("默认"), VISUAL | DROPDOWN_CUSTOM, nullptr,
				"默认", "Dev", "迷彩", "黑色", "白色", "灰色", "平面");
			CVar(NearPropFade, "近处模型淡出", false, VISUAL);
			CVar(NoPropFade, "禁用模型淡出", false, VISUAL);
		NAMESPACE_END(World)

		NAMESPACE_BEGIN(Beams) // as of now, these will stay out of the menu
			CVar(Model, "模型", std::string("sprites/physbeam.vmt"), VISUAL);
			CVar(Life, "生命", 2.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
			CVar(Width, "宽度", 2.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
			CVar(EndWidth, "End width", 2.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
			CVar(FadeLength, "淡出长度", 10.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 30.f);
			CVar(Amplitude, "振幅", 2.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
			CVar(Brightness, "亮度", 255.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 255.f);
			CVar(Speed, "速度", 0.2f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 5.f);
			CVar(Segments, "分段", 2, VISUAL | SLIDER_MIN, 1, 10);
			CVar(Color, "颜色", Color_t(255, 255, 255, 255), VISUAL);
			CVarEnum(Flags, "Flags", 0b10000000100000000, VISUAL | DROPDOWN_MULTI, nullptr,
				VA_LIST("Start entity", "End entity", "淡入", "淡出", "正弦噪声", "实体", "渐入", "渐出", "仅播放一次声音", "No tile", "使用命中箱", "Start visible", "End visible", "Is active", "永久", "Halobeam", "反向"),
				StartEntity = 1 << 0, EndEntity = 1 << 1, FadeIn = 1 << 2, FadeOut = 1 << 3, SineNoise = 1 << 4, Solid = 1 << 5, ShadeIn = 1 << 6, ShadeOut = 1 << 7, OnlyNoiseOnce = 1 << 8, NoTile = 1 << 9, UseHitboxes = 1 << 10, StartVisible = 1 << 11, EndVisible = 1 << 12, IsActive = 1 << 13, Forever = 1 << 14, Halobeam = 1 << 15, Reverse = 1 << 16);
		NAMESPACE_END(Beams)

		NAMESPACE_BEGIN(Line)
			CVar(TracersEnabled, "启用曳光线", false, VISUAL);
			CVar(DrawDuration, VA_LIST("绘制持续时间", "线条绘制持续时间"), 5.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
		NAMESPACE_END(Line)

		NAMESPACE_BEGIN(Hitbox)
			CVarEnum(BonesEnabled, VA_LIST("启用骨骼", "启用命中箱骨骼"), 0b00, VISUAL | DROPDOWN_MULTI, "关闭",
				VA_LIST("射击时", "命中时"),
				OnShot = 1 << 0, OnHit = 1 << 1);
			CVarEnum(BoundsEnabled, VA_LIST("启用边界框", "启用命中箱边界"), 0b000, VISUAL | DROPDOWN_MULTI, "关闭",
				VA_LIST("射击时", "命中时", "瞄准点"),
				OnShot = 1 << 0, OnHit = 1 << 1, AimPoint = 1 << 2);
			CVar(DrawDuration, VA_LIST("绘制持续时间", "Hitbox draw duration"), 5.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
		NAMESPACE_END(Hitbox)

		NAMESPACE_BEGIN(Prediction)
			CVarValues(PlayerPath, "玩家轨迹", 0, VISUAL, nullptr,
				"关闭", "线条", "分隔符", "间隔", "箭头", "方框");
			CVarValues(ProjectilePath, "抛射物轨迹", 0, VISUAL, nullptr,
				"关闭", "线条", "分隔符", "间隔", "箭头", "方框");
			CVar(SwingLines, "Swing lines", false, VISUAL);
			CVar(PlayerDrawDuration, VA_LIST("绘制持续时间", "Player path draw duration"), 5.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);
			CVar(ProjectileDrawDuration, VA_LIST("绘制持续时间", "Projectile path draw duration"), 5.f, VISUAL | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f);

			CVarValues(RealPath, "Real path", 0, NOSAVE | DEBUGVAR, nullptr,
				"关闭", "线条", "分隔符", "间隔", "箭头", "方框");
		NAMESPACE_END(Prediction)

		NAMESPACE_BEGIN(Simulation)
			CVarValues(TrajectoryPath, "弹道轨迹", 0, VISUAL, nullptr,
				"关闭", "线条", "分隔符", "间隔", "箭头", "方框");
			CVarValues(ShotPath, "射击轨迹", 0, VISUAL, nullptr,
				"关闭", "线条", "分隔符", "间隔", "箭头", "方框");
			CVarEnum(SplashRadius, "溅射半径", 0b0, VISUAL | DROPDOWN_MULTI, "关闭",
				VA_LIST("火箭", "黏弹", "榴弹", "耀斑", "##Divider", "Trace", "球体"),
				Rockets = 1 << 0, Stickies = 1 << 1, Pipes = 1 << 2, Flares = 1 << 3, Trace = 1 << 4, Sphere = 1 << 5,
				Enabled = Rockets | Stickies | Pipes | Flares);
			CVar(ProjectileCamera, "抛射物视角", false, VISUAL);
			CVar(ProjectileWindow, "Projectile window", WindowBox_t(), VISUAL | NOBIND);
			CVar(Box, VA_LIST("方框", "轨迹方框"), true, VISUAL);
		NAMESPACE_END(Simulation)

		NAMESPACE_BEGIN(Path)
			Enum(Style, Off, Line, Separators, Spaced, Arrows, Boxes);

			CVar(SeparatorSpacing, "分隔符间距", 4, NOSAVE | DEBUGVAR, 1, 16);
			CVar(SeparatorLength, "分隔符长度", 12.f, NOSAVE | DEBUGVAR, 2.f, 16.f);
		NAMESPACE_END(Path)

		NAMESPACE_BEGIN(Trajectory)
			CVar(Override, "模拟覆盖", false, NOSAVE | DEBUGVAR);
			CVar(Type, "类型", std::string("自定义"), NOSAVE | DEBUGVAR);
			CVar(OffsetX, "X轴偏移", 23.5f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -25.f, 25.f, 0.5f);
			CVar(OffsetY, "Y轴偏移", 12.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -25.f, 25.f, 0.5f);
			CVar(OffsetZ, "Z轴偏移", -3.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -25.f, 25.f, 0.5f);
			CVar(ForwardRedirect, "向前偏转", 2000.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 2000.f, 100.f);
			CVar(ForwardCutoff, "向前截断", 0.1f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 1.f, 0.1f);
			CVar(Hull, "Hull", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f, 0.5f);
			CVar(Speed, "速度", 1100.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 5000.f, 50.f);
			CVar(Gravity, "重力", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 800.f, 100.f);
			CVar(LifeTime, "存活时间", 10.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 10.f, 0.1f);
			CVar(UpVelocity, "Up velocity", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 1000.f, 50.f);
			CVar(AngularVelocityX, "X轴角速度", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -1000.f, 1000.f, 50.f);
			CVar(AngularVelocityY, "Y轴角速度", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -1000.f, 1000.f, 50.f);
			CVar(AngularVelocityZ, "Z轴角速度", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, -1000.f, 1000.f, 50.f);
			CVar(Drag, "Drag", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 2.f, 0.1f);
			CVar(DragX, "X轴阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(DragY, "Y轴阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(DragZ, "Z轴阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(AngularDragX, "X轴角阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(AngularDragY, "Y轴角阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(AngularDragZ, "Z轴角阻尼", 0.f, NOSAVE | DEBUGVAR | SLIDER_PRECISION, 0.f, 0.1f, 0.01f, "%.15g");
			CVar(MaxVelocity, "最大速度", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 4000.f, 50.f);
			CVar(MaxAngularVelocity, "Max angular velocity", 0.f, NOSAVE | DEBUGVAR | SLIDER_MIN | SLIDER_PRECISION, 0.f, 7200.f, 50.f);
		NAMESPACE_END(ProjectileTrajectory)
	NAMESPACE_END(Visuals)

	NAMESPACE_BEGIN(Misc)
		NAMESPACE_BEGIN(Movement)
			CVarEnum(AutoStrafe, "自动空中转向", 0, NONE, nullptr,
				VA_LIST("关闭", "Legit", "方向性"),
				Off, Legit, Directional);
			CVar(AutoStrafeTurnScale, VA_LIST("转向倍率", "Auto strafe turn scale"), 0.5f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 1.f, 0.1f);
			CVar(AutoStrafeMaxDelta, VA_LIST("Max delta", "Auto strafe max delta"), 180.f, SLIDER_CLAMP | SLIDER_PRECISION, 0.f, 180.f, 5.f);
			CVar(Bunnyhop, "连跳", false);
			CVar(EdgeJump, "边缘跳跃", false);
			CVar(AutoJumpbug, "自动跳跃规避", false);
			CVar(BreakJump, "Break jump", false);
			CVar(AutoRocketJump, "自动火箭跳", false);
			CVar(AutoCTap, "自动CTAP", false);
			CVar(AutoFaNJump, "自动击退跳跃", false);
			CVar(AutoRevJump, "自动预热跳跃", false);
			CVar(FastStop, "快速停止", false);
			CVar(FastAccelerate, "快速加速", false);
			CVar(DuckSpeed, "蹲伏速度", false);
			CVar(ShieldTurnRate, "Shield turn rate", false);
			CVar(NoPush, "防推挤", false);
			CVar(MovementLock, "移动锁定", false);

			CVar(AutoRocketJumpChokeGrounded, "地面阻塞", 1, NOSAVE | DEBUGVAR, 0, 3);
			CVar(AutoRocketJumpChokeAir, "空中阻塞", 1, NOSAVE | DEBUGVAR, 0, 3);
			CVar(AutoRocketJumpSkipGround, "跳过地面", 0, NOSAVE | DEBUGVAR, 0, 3);
			CVar(AutoRocketJumpSkipAir, "跳过空中", 1, NOSAVE | DEBUGVAR, 0, 3);
			CVar(AutoRocketJumpTimingOffset, "时间偏移", 0, NOSAVE | DEBUGVAR, 0, 3);
			CVar(AutoRocketJumpApplyAbove, "在上方应用偏移", 0, NOSAVE | DEBUGVAR, 0, 10);
		NAMESPACE_END(Movement)

		NAMESPACE_BEGIN(Automation)
			CVarEnum(AntiBackstab, "防背刺", 0, NONE, nullptr,
				VA_LIST("关闭", "偏航角", "俯仰角", "Fake"),
				Off, Yaw, Pitch, Fake);
			CVar(TauntControl, "Taunt control", false);
			CVar(KartControl, "Kart control", false);
			CVar(AntiAutobalance, "防自动平衡", false);
			CVar(AntiAFK, "防挂机", false);
			CVar(AutoF2Ignored, "自动忽略反对", false);
			CVar(AutoF1Priority, "自动优先赞成", false);
			CVar(AcceptItemDrops, "自动接受物品掉落", false);
		NAMESPACE_END(Automation)

		NAMESPACE_BEGIN(Exploits)
			CVar(PureBypass, "纯净服务器绕过", false);
			CVar(CheatsBypass, "Cheats bypass", false);
			CVar(UnlockCVars, "解锁控制台变量", false);
			CVar(EquipRegionUnlock, "装备区域解锁", false);
			CVar(BackpackExpander, "背包扩展", false);
			CVar(NoisemakerSpam, "噪音制造器连发", false);
			CVar(PingReducer, "延迟降低", false);
			CVar(PingTarget, "cl_cmdrate", 1, SLIDER_CLAMP, 1, 66);
		NAMESPACE_END(Exploits)

		NAMESPACE_BEGIN(Game)
			CVar(NetworkFix, "网络修复", false);
			CVar(SetupBonesOptimization, "Bones optimization", false);
			CVar(AntiCheatCompatibility, "反作弊兼容", false);

			CVar(AntiCheatCritHack, "反作弊暴击辅助", false, NOSAVE | DEBUGVAR);
		NAMESPACE_END(Game)

		NAMESPACE_BEGIN(Queueing)
			CVarEnum(ForceRegions, "Force regions", 0b0, DROPDOWN_MULTI, nullptr, // i'm not sure all of these are actually used for tf2 servers
				VA_LIST("亚特兰大", "芝加哥", "达拉斯", "Los Angeles", "西雅图", "弗吉尼亚", "##Divider", "阿姆斯特丹", "法尔肯施泰因", "法兰克福", "Helsinki", "伦敦", "马德里", "巴黎", "斯德哥尔摩", "维也纳", "华沙", "##Divider", "布宜诺斯艾利斯", "利马", "圣地亚哥", "圣保罗", "##Divider", "金奈", "迪拜", "香港", "孟买", "首尔", "新加坡", "东京", "##Divider", "悉尼", "##Divider", "约翰内斯堡"),
				// North America
				ATL = 1 << 0, // Atlanta
				ORD = 1 << 1, // Chicago
				DFW = 1 << 2, // Dallas
				LAX = 1 << 3, // Los Angeles
				SEA = 1 << 4, // Seattle (+DC_EAT?)
				IAD = 1 << 5, // Virginia
				// Europe
				AMS = 1 << 6, // Amsterdam
				FSN = 1 << 7, // Falkenstein
				FRA = 1 << 8, // Frankfurt
				HEL = 1 << 9, // Helsinki
				LHR = 1 << 10, // London
				MAD = 1 << 11, // Madrid
				PAR = 1 << 12, // Paris
				STO = 1 << 13, // Stockholm
				VIE = 1 << 14, // Vienna
				WAW = 1 << 15, // Warsaw
				// South America
				EZE = 1 << 16, // Buenos Aires
				LIM = 1 << 17, // Lima
				SCL = 1 << 18, // Santiago
				GRU = 1 << 19, // Sao Paulo
				// Asia
				MAA = 1 << 20, // Chennai
				DXB = 1 << 21, // Dubai
				HKG = 1 << 22, // Hong Kong
				BOM = 1 << 23, // Mumbai
				SEO = 1 << 24, // Seoul
				SGP = 1 << 25, // Singapore
				TYO = 1 << 26, // Tokyo
				// Australia
				SYD = 1 << 27, // Sydney
				// Africa
				JNB = 1 << 28, // Johannesburg
			);
			CVar(ExtendQueue, "延长队列", false);
			CVar(AutoCasualQueue, "自动加入休闲队列", false);
		NAMESPACE_END(Queueing)

		NAMESPACE_BEGIN(MannVsMachine, Mann vs. Machine)
			CVar(InstantRespawn, "立即重生", false);
			CVar(InstantRevive, "立即复活", false);
			CVar(AllowInspect, "允许检查", false);
		NAMESPACE_END(Sound)

		NAMESPACE_BEGIN(Sound)
			CVarEnum(Block, VA_LIST("Block", "声音屏蔽"), 0b0000, DROPDOWN_MULTI, nullptr,
				VA_LIST("Footsteps", "噪音制造器", "平底锅", "水面"),
				Footsteps = 1 << 0, Noisemaker = 1 << 1, FryingPan = 1 << 2, Water = 1 << 3);
			CVar(HitsoundAlways, "Hitsound always", false);
			CVar(RemoveDSP, "移除DSP音效", false);
			CVar(GiantWeaponSounds, "Giant weapon sounds", false);
		NAMESPACE_END(Sound)
	NAMESPACE_END(Misc)

	NAMESPACE_BEGIN(Logging)
		CVarEnum(Logs, "日志", 0b0000011, DROPDOWN_MULTI, "关闭",
			VA_LIST("投票开始", "投票结果", "职业变更", "伤害", "作弊检测", "标签", "别名", "解析器"),
			VoteStart = 1 << 0, VoteCast = 1 << 1, ClassChanges = 1 << 2, Damage = 1 << 3, CheatDetection = 1 << 4, Tags = 1 << 5, Aliases = 1 << 6, Resolver = 1 << 7);
		Enum(LogTo, Toasts = 1 << 0, Chat = 1 << 1, Party = 1 << 2, Console = 1 << 3, Menu = 1 << 4, Debug = 1 << 5);
		CVarEnum(NotificationPosition, "通知位置", 0, VISUAL, nullptr,
			VA_LIST("左上", "右上", "左下", "右下"),
			TopLeft, TopRight, BottomLeft, BottomRight);
		CVar(NotificationTime, "通知持续时间", 5.f, VISUAL, 0.5f, 5.f, 0.5f);
		CVar(MaxNotifications, "最大通知数量", 10, VISUAL | SLIDER_MIN, 1, 10);

		NAMESPACE_BEGIN(VoteStart, Logging)
			CVarValues(LogTo, "投票开始日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(VoteStart)

		NAMESPACE_BEGIN(VoteCast, Logging)
			CVarValues(LogTo, "投票日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(VoteCast)

		NAMESPACE_BEGIN(ClassChange, Logging)
			CVarValues(LogTo, "职业变更日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(ClassChange)

		NAMESPACE_BEGIN(Damage, Logging)
			CVarValues(LogTo, "伤害日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(Damage)

		NAMESPACE_BEGIN(CheatDetection, Logging)
			CVarValues(LogTo, "作弊检测日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(CheatDetection)

		NAMESPACE_BEGIN(Tags, Logging)
			CVarValues(LogTo, "标签日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(Tags)

		NAMESPACE_BEGIN(Aliases, Logging)
			CVarValues(LogTo, "别名日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(Aliases)

		NAMESPACE_BEGIN(Resolver, Logging)
			CVarValues(LogTo, "解析器日志输出到", 0b000001, DROPDOWN_MULTI, nullptr,
				"弹出通知", "聊天", "队伍", "控制台", "菜单", "调试");
		NAMESPACE_END(Resolver)
	NAMESPACE_END(Logging)

	NAMESPACE_BEGIN(CheatDetection, Cheat Detection)
		CVarEnum(Methods, "检测方式", 0b0000, DROPDOWN_MULTI, nullptr,
			VA_LIST("无效俯仰角", "数据包阻塞", "甩枪瞄准", "蹲伏速度"),
			InvalidPitch = 1 << 0, PacketChoking = 1 << 1, AimFlicking = 1 << 2, DuckSpeed = 1 << 3);
		CVar(DetectionsRequired, "所需检测次数", 10, SLIDER_MIN, 0, 50);
		CVar(MinChoking, "最小阻塞量", 20, SLIDER_MIN, 4, 22);
		CVar(MinFlick, "最小甩动角度", 20.f, SLIDER_PRECISION, 10.f, 30.f); // min flick size to suspect
		CVar(MaxNoise, "最大甩动噪声", 1.f, SLIDER_PRECISION, 1.f, 10.f); // max difference between angles before and after flick
	NAMESPACE_END(CheatDetection)

	NAMESPACE_BEGIN(Debug)
		CVar(Info, "调试信息", false, NOSAVE);
		CVar(Logging, "调试日志", false, NOSAVE);
		CVar(Options, "调试选项", false, NOSAVE);
		CVar(CrashLogging, "崩溃日志", true, NOBIND);

#ifdef DEBUG_TRACES
		CVar(VisualizeTraces, "可视化射线", false, NOSAVE);
		CVar(VisualizeTraceHits, "可视化射线命中", false, NOSAVE);
#endif

		CVar(DrawHitboxes, "显示命中箱", false, NOSAVE);
	NAMESPACE_END(Debug)
NAMESPACE_END(Vars)