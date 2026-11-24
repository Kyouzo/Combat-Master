# Module: gclient.cconst

ACT_CHARGE_REFUND = 'act_charge_refund'
ACT_HOMIE_BP_CODE = 'act_homie_bp'
ACT_ID_SEVEN_SINS_MAIN = 1402
ADSORB_TICK_MAX_SPEED = 0.2
AD_PERMISSION_CALENDAR = 'android.permission.WRITE_CALENDAR'
AD_PERMISSION_CAMERA = 'android.permission.CAMERA'
AD_PERMISSION_LOCATION = 'android.permission.ACCESS_COARSE_LOCATION'
AD_PERMISSION_LOCATION_COARSE = 'android.permission.ACCESS_COARSE_LOCATION'
AD_PERMISSION_LOCATION_FINE = 'android.permission.ACCESS_FINE_LOCATION'
AD_PERMISSION_RECORD = 'RECORD'
AD_PERMISSION_STORAGE = 'android.permission.WRITE_EXTERNAL_STORAGE'
AD_PERMISSION_STORAGE_READ = 'android.permission.READ_EXTERNAL_STORAGE'
AD_PERMISSION_STORAGE_READ_IMAGE = 'android.permission.READ_MEDIA_IMAGES'
AD_RECORD_FIRST_GAME = 'first_game'
AD_RECORD_JOIN_GAME = 'battle'
AD_RECORD_KEY_BUY_ITEM_COUNT = 'ad_buy_item_count'
AD_RECORD_KEY_COIN_COST = 'ad_coin_cost'
AD_RECORD_KEY_KILL = 'ad_kill'
AD_RECORD_KEY_MISSION = 'ad_mission'
AD_RECORD_KEY_SKILL_COUNT = 'ad_skill_count'
AD_RECORD_WIN_GAME = 'win_battle'
AIM_ENEMY_FADE_IN_TIME = 0.2
AIM_ENEMY_FADE_OUT_TIME = 0.5
AIRCRAFT_UNIT_MODEL_ID = 662
AIRDROP_MARK_LAND_EFFECT_ID = 156
AIRDROP_SHOP_CIRCLE_RANGE = 200.0
AIRDROP_SHOP_ITEM_ID_UAV = 7
AIRDROP_SHOP_UAV_CIRCLE_RANGE = 500.0
AMMO_RECOMMAND_CD = 45
AMMO_RECOMMAND_CLOSE_TIME = 6
AMMO_RECOMMAND_GAME_TIME = 300
APPLY_PARA_MASTER_CD = 10
ARMOR_ICON_MOVE_SCALE = 3.0
ARMY_MESSAGE_MODIFY = '战队宣言'
ARMY_NAME_MODIFY = '战队名称'
ARMY_NICKNAME = '战队昵称'
ASK_HELP_VISIBLE_TIME = 60
ASSIST_AIM_FACTOR_TIME_PASS = 0.5
ASSIST_AIM_FACTOR_TIME_PASS_3 = 0.125
ASSIST_AIM_NEW_DATA_STAMP = 1677859200
AUTO_CANCEL_TEAM_INVITE_TIME = 20
AUTO_FIRE_AIM_DISTANCE_DEFAULT = 3
AUTO_FIRE_AIM_RADIUS_PIX_DEFAULT = 100
AUTO_FIRE_FSM_INTERVAL = 0.1
AUTO_FIRE_LOCK_TIME = 0.4
AUTO_FIRE_MISS_TIME = 0.4
AVATAR_BONE_HEAD = 'biped Head'
AVATAR_BONE_LFOOT = 'biped L Foot'
AVATAR_BONE_LHAND = 'biped L Hand'
AVATAR_BONE_PELVIS = 'HP_Pelvis'
AVATAR_BONE_RFOOT = 'biped R Foot'
AVATAR_BONE_RHAND = 'biped R Hand'
AVATAR_TOPLOGO_BONE = 'biped Spine1'
AVATAR_TOPLOGO_HIT_ME_SHOW_TIME = 3.0
class ActionKey(object):
    InteractivePress = 1
    InteractiveRelease = 2

class AssistAimFollowTriggerMode(enum):
    AdsIn = 3
    AdsNoShoot = 4
    AdsOut = 6
    AdsShoot = 5
    NoAdsNoShoot = 1
    NoAdsShoot = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class AssistAimMode(enum):
    AdsorbTarget = 1
    AimAndFollow = 9
    AimAndShoot = 8
    AimAndShootNoSearch = 21
    AimAndShootNoSearchFireAction = 24
    Follow = 7
    MagicBullet = 22
    Mark = 6
    Melee = 5
    SearchTarget = 4
    ShootAdsorb = 2
    SlowDown = 3
    TracingNoSearch = 20
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

BAN_INPUT_BLASTING_OPERATION = 15
BAN_INPUT_DRONE = 13
BAN_INPUT_EXECUTE = 12
BAN_INPUT_HELPING = 8
BAN_INPUT_HERO_SELECT = 6
BAN_INPUT_REASON_DEAD = 1
BAN_INPUT_REASON_GAME_STATE_WAITING = 11
BAN_INPUT_REASON_GRAPH_CONTROL = 3
BAN_INPUT_REASON_GUN_REFIT = 5
BAN_INPUT_REASON_ITEM_USING = 4
BAN_INPUT_REASON_LIGHT_ATTACK = 10
BAN_INPUT_REASON_RECONNECT = 2
BAN_INPUT_REASON_ROOKIEGUIDE = 9
BAN_INPUT_USE_SKILL = 14
BAN_INPUT_VEHICLE = 7
BAN_REASON_FIREWALL = 3
BAN_REASON_FLASH_BOMB = 1
BAN_REASON_KRAKEN = 2
BATTLEROYALE_MATCH_ID = 1006
BATTLEROYALE_MATCH_ID_RANK = 1004
BE_HUNTED_CONTRACT_ID = -1
BIG_EVENT_ID = 2
BIG_MAP_CHANGE_ICON_SCALE = 1.2
BIG_MAP_VEHICLE_SHOW_SCALE = 0.5
BLACK_IMG = 1000473
BLASTING_ROUND_SETTLE_DELAY = 1
BLASTING_ROUND_SETTLE_DELAY_AFTER_WATCH = 1
BLASTING_WATCH_LAST_KILL_AFTER_WATCH = 3.5
BLASTING_WATCH_LAST_KILL_DELAY = 4
BLASTING_WATCH_TEAMMATE_DELAY = 3
BOMB_PATH_EFFECT_ID = 7
BOMB_PATH_EFFECT_SPEED = 30.0
BOMB_PATH_EFFECT_SPEED_LOW = 15.0
BOMB_SHOW_CLOSE_DISTANCE = 5
BOMB_SHOW_DISTANCE = 25
BOX_JUMP_DOWN_ACC = -24
BOX_JUMP_HORIZONTAL_FACTOR = 0
BOX_JUMP_MAX_HORIZONTAL_LIMIT = 10
BOX_JUMP_MAX_SPEED_LIMIT = 40
BOX_JUMP_NORMAL_SPEED_FACTOR = 10
BOX_JUMP_UP_ACC = -28
BOX_JUMP_UP_MAXTIME = 15
BRAZIL_GACHA_LIMIT_TIME = 1773705599
class BRAZIL_ROLL_STATE(enum):
    FiveRoll = 0
    TenRoll = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

BREAK_STUCK_CD_TIME = 1800
BREAK_STUCK_WAIT_TIME = 20
class BannerRule(enum):
    CompletedAct = 3
    OnlyOnce = 2
    SameDay = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class BigMapSelectPosMode(enum):
    AirDropShop = 1
    AirDropShopUav = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class BorderFlag(enum):
    Behind = 64
    Bottom = 8
    BottomLeft = 24
    BottomRight = 40
    Empty = 0
    InScreen = 2
    Left = 16
    Right = 32
    Top = 4
    TopLeft = 20
    TopRight = 36
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

CALCULATION_COUNTDOWN_TIME = 60.0
CALCULATION_TEAMMATE_DISPLAY_TIME = 2.8
CALCULATION_VICTORY_RESULT_STAY_TIME = 3.0
CAMERA_ID_AIRPLANE = 3
CAMERA_ID_ALS_TPS = 9
CAMERA_ID_BLEACH_SWORD = 39
CAMERA_ID_BOXING_HIT = 38
CAMERA_ID_CALCULATION = 13
CAMERA_ID_CHARACTER_TPS = 8
CAMERA_ID_COMMON_TPS = 5
CAMERA_ID_DEATH = 7
CAMERA_ID_DEFAULT = 0
CAMERA_ID_DYING = 12
CAMERA_ID_EMOTE = 19
CAMERA_ID_EMOTE_ENVY_SIN = 43
CAMERA_ID_EMOTE_SPEC = 31
CAMERA_ID_EXECUTE = 18
CAMERA_ID_FREEFALL = 1
CAMERA_ID_FREEFALL_FROM_CLOSE_PARACHUTE = 20
CAMERA_ID_GREAT_SWORD = 27
CAMERA_ID_HELICOPTER = 21
CAMERA_ID_HELICOPTER_LEANOUT = 22
CAMERA_ID_HELICOPTER_LEANOUT_LB = 24
CAMERA_ID_HELICOPTER_LEANOUT_RB = 23
CAMERA_ID_INTRO_CINEMATICS = 17
CAMERA_ID_JUREN_FLY = 30
CAMERA_ID_LANDGROUND = 4
CAMERA_ID_LIGHT_ATTACK = 16
CAMERA_ID_LOOK_AROUND = 25
CAMERA_ID_MOTORBIKE = 42
CAMERA_ID_NEW_MISSILE_SPELL = 29
CAMERA_ID_PARACHUTE = 26
CAMERA_ID_SEVEN_DEADLY_SINS = 41
CAMERA_ID_STROP = 6
CAMERA_ID_STROP_ENVY_SIN = 40
CAMERA_ID_VEHICLE = 10
CAMERA_ID_VEHICLE_LEANOUT = 11
CAMERA_ID_VEHICLE_LEANOUT_LB = 15
CAMERA_ID_VEHICLE_LEANOUT_RB = 14
CAMERA_ID_VEHICLE_LOW = 37
CAMO_SHOP_OPEN_TIME = 1775232000
CANCEL_EXECUTE_CD_TIME = 0.3
CAN_ROTATE_GUN_ON_TOUCH_END = True
CHARACTER_ATTACHMENT_FOCUS_DISTANCE = 100
CHECK_ADS_MARK_INTERVAL = 0.2
CHECK_AIM_ENEMY_INTERVAL = 0.2
CHECK_AIM_ENEMY_MAX_DISTANCE = 500
CHECK_CAMERA_INTERVAL = 0.5
CHECK_STROP_ENTER_SHOOT_TEST = True
CHIP_SWITCHES = False
CLAN_MESSAGE_CREATE = '兵团宣言创建'
CLAN_MESSAGE_MODIFY = '兵团宣言修改'
CLAN_NAME_CREATE = '兵团名称创建'
CLAN_NAME_MODIFY = '兵团改名'
CLIENT_BATTLEROYALE_MATCH_ID = 10062
COMBAT_ITEM_EFFECT_VISIBLE_DISTANCE = 6400
COMBAT_ITEM_SCALE_EFFECT_DISTANCE = 100
COMBAT_ITEM_SCALE_EFFECT_SCALE = 0.5
COMMON_UP_POINT_ITEM_ID = 4100000340
CONTINUE_KILL_COUNT_FOR_VX_EFFECT = 5
CROUCH_WAY_CLICK = 0
CROUCH_WAY_LONG_CLICK = 1
CROUCH_WAY_ONE_CLICK_CP = 2
CUE_AUTO_POP_GRAPH = 32902
CUE_AUTO_PUSH_GRAPH = 32901
CUE_DOCKING_DETECT = 32817
CUE_HIDE_AND_SHOW_WEAPON_EFFECT = 68
CUE_SINGAL_EVENT = 32761
CUE_SINGAL_PLAYER_EVENT = 1000
CUE_SINGAL_REPLAY_ROBOT_EVENT = 1001
CUE_TYPE_ADS_STATE = 9
CUE_TYPE_AIRPLANE_ENV_PARAM = 41
CUE_TYPE_ANIM_END_DETACH_ITEMCASE_SFX = 60
CUE_TYPE_ANIM_END_DETACH_MELEE_SFX = 58
CUE_TYPE_ANIM_END_DETACH_SFX = 56
CUE_TYPE_ATTACH_EXECUTE_FREEZE_MODEL = 65
CUE_TYPE_ATTACH_EXECUTE_MODEL = 72
CUE_TYPE_ATTACH_LEFTHAND_WEAPON = 24
CUE_TYPE_ATTACH_NORMAL_MODEL = 62
CUE_TYPE_ATTACH_WEAPON_SPECIAL_MODEL = 73
CUE_TYPE_BAN_HANDIK = 28
CUE_TYPE_BREAK_UNITSTATE = 19
CUE_TYPE_CAMERA_BLUR = 70
CUE_TYPE_CAMERA_SFX = 5
CUE_TYPE_CAMERA_SHAKE = 69
CUE_TYPE_CLEAR_GUN_SFX = 42
CUE_TYPE_CREEP_STAND_OK = 31
CUE_TYPE_DELAY_FIRE = 18
CUE_TYPE_EFFECT_ATTACH_DETACH = 32
CUE_TYPE_ENABLE_HANDIK = 12
CUE_TYPE_EXECUTE_THIRD_PERSON_MODEL = 63
CUE_TYPE_FIRE_BREAK = 21
CUE_TYPE_FIRE_END = 2
CUE_TYPE_FOOT = 25
CUE_TYPE_FPS_CAMERA_HAND_OFFSET_ENABLE = 36
CUE_TYPE_FPS_CAMERA_ROTATE = 33
CUE_TYPE_FPS_CAMERA_ROTATE_ENABLE = 34
CUE_TYPE_GUNFIRE_SOUND_EVENT = 54
CUE_TYPE_GUN_ANIM_SFX = 55
CUE_TYPE_GUN_FIRE_BULLET_EFFECT = 39
CUE_TYPE_GUN_FIRE_CAMERA_EFFECT = 40
CUE_TYPE_GUN_FIRE_MUZZLE_EFFECT = 38
CUE_TYPE_GUN_SFX = 6
CUE_TYPE_HAND_ANIM_SFX = 61
CUE_TYPE_HAND_MOVESTATE_CHANGE = 17
CUE_TYPE_HIDE_WEAPON = 27
CUE_TYPE_INTRO_ATTACH_EFFECT = 74
CUE_TYPE_INTRO_ATTACH_SPECIAL_MODEL = 75
CUE_TYPE_ITEMCASE_ANIM_SFX = 59
CUE_TYPE_LEFTHAND_WEAPON_SFX = 64
CUE_TYPE_MELEE_ANIM_SFX = 57
CUE_TYPE_MOTION_BLUR_TO_PERCENT = 29
CUE_TYPE_OPTIC_MODEL_CHANGE = 22
CUE_TYPE_RELOAD_AMMO = 16
CUE_TYPE_RELOAD_CAMERA_AIM = 26
CUE_TYPE_RELOAD_CHARGER_CONTROL = 13
CUE_TYPE_RELOAD_END = 14
CUE_TYPE_SEND_EVENT_TO_3P = 37
CUE_TYPE_SOUND_BREAK = 23
CUE_TYPE_SOUND_EVENT = 8
CUE_TYPE_SOUND_FAR_EVENT = 7
CUE_TYPE_SPELL_EVENT = 3
CUE_TYPE_SPELL_READY_EVENT = 67
CUE_TYPE_STOP_SOUND_BY_ID = 71
CUE_TYPE_SWITCH_WEAPON = 20
CUE_TYPE_VARIABLE_EVENT_SYNC_STACK = 30
CUE_TYPE_VARIABLE_HAND_TO_WEAPON = 66
CUE_TYPE_WEAPON_ATTACH = 11
CUE_TYPE_WEAPON_SHOW_EFFECT = 53
CURRENT_ENGINE_VERSION = 650012
CURSOR_DISPLAYED_REASON_FOR_AIRDROP = 5
CURSOR_DISPLAYED_REASON_FOR_BACKGROUND = 20
CURSOR_DISPLAYED_REASON_FOR_BACKPACK = 4
CURSOR_DISPLAYED_REASON_FOR_BIG_MAP = 13
CURSOR_DISPLAYED_REASON_FOR_CALCULATION = 2
CURSOR_DISPLAYED_REASON_FOR_FIELD_SHOP = 14
CURSOR_DISPLAYED_REASON_FOR_GAMETIPS = 8
CURSOR_DISPLAYED_REASON_FOR_GUNREFIT = 7
CURSOR_DISPLAYED_REASON_FOR_HALL = 18
CURSOR_DISPLAYED_REASON_FOR_HERO_CHOOSE = 11
CURSOR_DISPLAYED_REASON_FOR_HUD_REPORT = 23
CURSOR_DISPLAYED_REASON_FOR_INPUT_CTRL = 15
CURSOR_DISPLAYED_REASON_FOR_PARA_TRAINER_CHOOSE = 10
CURSOR_DISPLAYED_REASON_FOR_PC_GAME_CHAT = 19
CURSOR_DISPLAYED_REASON_FOR_PICKUP_LIST = 17
CURSOR_DISPLAYED_REASON_FOR_REPLAY = 1
CURSOR_DISPLAYED_REASON_FOR_SCOREBOARD = 16
CURSOR_DISPLAYED_REASON_FOR_SETTING = 9
CURSOR_DISPLAYED_REASON_FOR_SHOP = 6
CURSOR_DISPLAYED_REASON_FOR_SKILL_UI = 21
CURSOR_DISPLAYED_REASON_FOR_TALENT_CHOOSE = 3
CURSOR_DISPLAYED_REASON_FOR_VEHICLE_SEAT_CHANGE = 12
CURSOR_DISPLAYED_REASON_FOR_ZOMBIE_CHANGE_POP = 22
CUSTOMER_SERVICE_URL = 'https://gm.163.com/user_help.html?paper_id=4415'
class ChangeMaterialFunc(enum):
    CustomMaterial = 1
    CustomMaterialWholeBody = 2
    Empty = 0
    ShaderGraph = 3
    ShaderGraphWholeBody = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CharctrlResizeHeightReason(enum):
    Cross = 1
    Default = 0
    Dying = 2
    Rescue = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CombatStatusEnum(enum):
    BeHit = 2
    Fire = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CommonClickMode(enum):
    Double = 2
    Empty = 0
    Long = 3
    Single = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CommonItemTag(enum):
    Collection = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CommonPopBoxNeedShow(enum):
    CrossPlatformTip = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class CommonTopLogoIcon(enum):
    AirDrop = 139
    Hunt = 156
    MissionHunt = 148
    MissionOccupy = 146
    MissionSearch = 147
    MissionSmall = 172
    OccupyTarget = 154
    SearchBox = 155
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ControllerSensitivityCurve(enum):
    DYNAMIC = 3
    LINEAR = 1
    NORMAL = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

DATA_CACHE_NAME_COMBAT_HISTORY = 'CombatHistory'
DATA_CACHE_NAME_LBS_GUN_INFO = 'LBSGunInfo'
DATA_CACHE_NAME_LBS_TOTAL_RANK = 'LBSTotalRankInfo'
DATA_CACHE_NAME_YEAR_REVIEW_DATA = 'YEAR_REVIEW_DATA'
DATA_CACHE_NAME_ZONE_INFO = 'ZoneCombatInfo'
DEBRUIJN32_NUMBER = 125613361
DEBUFF_TIPS_OPEN = True
DEBUG_PRINT_PARACHUTE_SPEED = False
DEBUG_SHOW_PC_TIPS = True
DEFAULT_EXECUTE_DURATIONMS = 4500.0
DEFAULT_EXECUTE_ITEM_ID = 6050000010
DEFAULT_FPS_EXECUTE_ITEM_ID = 6050000266
DEFAULT_HALL_SUIT_ID = 3000000010
DEFAULT_HERO_FPS_MODEL = 229
DEFAULT_HERO_MODEL_ID = 58
DEFAULT_JUMP_TOP_HEIGHT = -100
DEFAULT_LOGIN_VIDEO_ID = 30029
DEFAULT_LOGIN_VIDEO_NAME = 'og_login_video.mp4'
DEFAULT_MAX_BUY_LIMIT = 50
DEFAULT_ROOT_LEVEL_NAME = '$root'
DEFAULT_USE_FPS_CAMERA_ON_PARACHUTE = True
DELAY_SHOOT_REASON_EMPTY_AMMO = 9
DELAY_SHOOT_REASON_FOR_CLIMB = 10
DELAY_SHOOT_REASON_FOR_CROSS = 11
DELAY_SHOOT_REASON_FOR_FIRE_REAL_ADS = 5
DELAY_SHOOT_REASON_FOR_LEFTHAND_BOMB = 12
DELAY_SHOOT_REASON_FOR_RAISEWEAPON = 1
DELAY_SHOOT_REASON_FOR_RECHAMBER = 4
DELAY_SHOOT_REASON_FOR_RELOAD = 3
DELAY_SHOOT_REASON_FOR_RELOAD_BREAK = 7
DELAY_SHOOT_REASON_FOR_SERVER_RELOAD = 13
DELAY_SHOOT_REASON_FOR_SPRINT = 2
DELAY_SHOOT_REASON_FOR_STROP = 8
DELAY_SHOOT_REASON_FOR_WAIT_MODEL_CUE = 6
DELAY_SHOOT_REASON_ONSHOT_FIRE_RELEASE = 14
DELAY_SHOOT_REASON_ONSHOT_PLAY_EMOTE = 15
DOCKING_MARK_EDGE_DISTANCE = 0.5
DOUBLE_EMOTE_DESC_ID = 23006
DOUBLE_EMOTE_ICON = 19316
DOUBLE_EMOTE_INVITE_TIPS_ID = 23007
DOUBLE_EMOTE_NEARBY_TIPS_ID = 23008
def DecodeRankWindowKey(rank_window_key): ...

class DetectionConfigType(enum):
    LayoutIndex = 1
    SensitivityIndex = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class DualShowType(enum):
    Default = 0
    Gacha = 1
    GunSmith = 3
    Warehouse = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

EInputType_ALPHABER = 2
EInputType_ALPHANUMERIC = 3
EInputType_EMAILADDRESS = 4
EInputType_NONE = 6
EInputType_NORMAL = 0
EInputType_NUMBER = 1
EInputType_PASSWORD = 5
ENABLE_VEHICLE_HIT_STUCK_CORRECT = True
class ENGINE_VERSION(object):
    DEV = 650000
    V202101 = 530045
    V202302 = 639267
    V202302_01 = 639268
    V202302_02 = 639271
    V202302_03 = 639273
    V202302_04 = 639274
    V202302_05 = 639275
    V202303 = 650000
    V202303_01 = 650001
    V202303_02 = 650002
    V202303_03 = 650003
    V202303_04 = 650004
    V202303_05 = 650005
    V202303_06 = 650006
    V202303_07 = 650007
    V202303_12 = 650012
    V202303_13 = 650013
    V202303_14 = 650014
    V202303_15 = 650015
    V202303_16 = 650016
    V202303_17 = 650017
    V202303_DEV = 650200
    V202401 = 750000
    V202401_04 = 750004
    V202401_05 = 750005

ENGINE_VERSION_2024_OR_NEWER = False
ENGINE_VERSION_VEHICLE_CCT = True
ENVSENSOR_FILTER_INFO = 15
EPostProcessGroup_AfterTonemapping = 4
EPostProcessGroup_BeforeAll = 0
EPostProcessGroup_BeforeSky = 1
EPostProcessGroup_BeforeTonemapping = 3
EPostProcessGroup_BeforeTranslucency = 2
EPostProcessGroup_BeforeUI = 5
EPostProcessGroup_Max = 6
EVENT_PROCESS_SIGNAL = 32779
EXECUTE_CD_TIME = 2
EXECUTE_DISSOLVE_OPEN = False
EXECUTE_DYING_TO_DEATH = True
EXECUTE_FIT_POSITION = False
EXECUTION_ITEM_ID_NUKE_NECK = 6050000010
EXTRA_EMOTE_WHEEL = True
EnableDLCCheck = True
def EncodeRankWindowKey(rank_tab, rank_key): ...

F1_MAX_RATIO = 3.0
F2_MAX_RATIO = 5.0
FACE_BASE_MAP_GUID = 'fc7f12f4-d3cf-47fb-b435-624ccc9e99e8'
FOG_OFFSET_NORMAL = 50
FOG_OFFSET_ON_AIRCRAFT = 350
FORCE_OPEN_PARACHUTE_AIRPLANE = 1
FORCE_OPEN_PARACHUTE_ALWAYS = 0
FORCE_OPEN_PARACHUTE_CLOSE = 2
FPS_MOVE_GRAPH = 'FPS/Hand/fps_main_moveActions.graph'
FREEFALL_FORWARD_ACCELERATION = 20
FREEFALL_FORWARD_ACCELERATION_FOR_UAV = 100
FREEFALL_GRAVITY_ACC_RATIO = -7.5
FREEFALL_MAX_MOVE_X = 15.0
FREEFALL_MAX_MOVE_Z = 33.333333333333336
FREEFALL_MAX_MOVE_Z_FOR_UAV = 33.333333333333336
FREEFALL_MAX_Y = 36.11111111111111
FREEFALL_MIN_Y = 13.88888888888889
FREEFALL_NORMAL_Y = 25.0
FREEFALL_SHAKE_SPEED_UP_THRESHOLD = 0.5
FRIEND_RECOMMEND = '好友推荐'
FRIEND_SEARCH = '好友搜索'
FULL_SLIDE_INTERVAL_ENABLE = True
class FaceCustomType(enum):
    BoneEye = 2000
    BoneJaw = 2003
    BoneMouth = 2002
    BoneNose = 2001
    Hair = 1002
    HairColor = 1006
    Mask = 1003
    Mustache = 1005
    Scar = 1004
    SkinColor = 1001
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class FailRecoverSpeedReason(enum):
    HOOK = None
    KATYA = None
    NONE = None
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

def FindLowestBit1(bit_number): ...

class FireMode(enum):
    FIRE_ADS = 2
    FIRE_DIY = 4
    FIRE_ONLY = 1
    FIRE_REAL_ADS = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class FlagSFState(enum):
    Battle = 4
    EnemySide = 3
    Lock = 0
    OurSide = 2
    White = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class FpsUnitModelIdHardCode(enum):
    ParachuteL = 16
    ParachuteR = 17
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class FrontSightMode(enum):
    Circle = 2
    Cross = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class FuncCompParachuteStage(enum):
    FreeFall = 1
    FreeFallWithGun = 3
    OnAircraft = 0
    Parachute = 2
    ParachuteEnd = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

GAMESTATE_CREATEROLE = 4
GAMESTATE_LOADING = 5
GAMESTATE_PLAYING = 6
GAMESTATE_PRELOADING = 3
GAMESTATE_SELSERVER = 2
GAMESTATE_START = 1
GAMESTATE_UNKNOWN = 0
GAME_SOUND_TIPS_FAR_RATIO = 1.0
GAME_SOUND_TIPS_FAR_RATIO_SQUAD_FIGHT = 1.0
GMSDK_TYPE_CLIENT_URL = 3
GMSDK_TYPE_CUSTOMERSERVICE = 1
GMSDK_TYPE_EXTRA_QUESTION = 2
GMSDK_TYPE_SPRITE = 0
GRAND_THEFT_TIPS_TYPE_AIRDROP = 2
GRAND_THEFT_TIPS_TYPE_CASH_UP = 0
GRAND_THEFT_TIPS_TYPE_ENEMY_HELICOPTER = 1
GRAND_THEFT_TIPS_TYPE_ENTER_GAME = 8
GRAND_THEFT_TIPS_TYPE_FEVER_TIME = 7
GRAND_THEFT_TIPS_TYPE_FIRST = 2
GRAND_THEFT_TIPS_TYPE_LOSE_FIRST = 4
GRAND_THEFT_TIPS_TYPE_MARKED = 1
GRAND_THEFT_TIPS_TYPE_MONEY_PROGRESS = 3
GRAND_THEFT_TIPS_TYPE_OTHER_MARKED = 9
GRAND_THEFT_TIPS_TYPE_PROGRESS_ENEMY = 6
GRAND_THEFT_TIPS_TYPE_PROGRESS_FRIEND = 5
GRAND_THEFT_TIPS_TYPE_RE_FIRST = 3
GRAND_THEFT_TIPS_TYPE_SAVE_MACHINE = 4
GRAND_THEFT_TIPS_TYPE_SELF_HELICOPTER = 0
GRAVITY_DISABLE_REASON_KNOCK_UP = 3
GRAVITY_DISABLE_REASON_PARA = 2
GRAVITY_DISABLE_REASON_SPELL = 4
GRAVITY_DISABLE_REASON_SWIM = 1
GRENADE_LAUNCHER_ITEM_ID = 471
GUNSMITH_FINETUNE_ENABLE = False
GUN_KILL_EFFECT_DEFAULT_TIME = 3.0
GUN_SPELL_HIT_ENEMY_MARK_INTERVAL = 60
GYROSCOPE_DEAD_RESPONSE_X_RADIAN = 3
GYROSCOPE_MAX_MOVE_SPEED_PER_SEC = 720.0
GYROSCOPE_ROTATION_RATE_THRESHOLD = 0.05
GYROSCOPE_TYPE = 3
class GameInputType(enum):
    MouseInput = 3
    MouseMove = 2
    MoveInput = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GameSound(enum):
    AR = 6
    Bomb = 2
    ClimbWall = 15
    CompoundBow = 5
    FootStep = 1
    GrapplingHook = 18
    Gun = 0
    LMG = 9
    MR = 10
    PT = 12
    Parachute = 3
    RL = 13
    SG = 8
    SMG = 7
    SR = 11
    SkullBomb = 16
    ThrusterPack = 17
    TransferBomb = 14
    Vehicle = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

def GetFallActionByRollPitchParachute(pitch, roll): ...

def GetFallActionByXYFreeFall(x, y): ...

class GlobalSensiMode(enum):
    HIGH = 3
    LOW = 1
    MID = 2
    USER = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GraphDisableSlaveReason(enum):
    DEFAULT = 0
    EXECUTION = 2
    KNOCK_DOWN = 3
    LOSE_CLIENT = 1
    PARACHUTE_LOSE_CLIENT = 4
    ROBOT_CONTROL = 5
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GunProperty(enum):
    accuracy_attri = 3
    def add_string(name, value): ...
    damage_attri = 0
    fire_rate_attri = 5
    flexibility_attri = 4
    def from_string(name): ...
    name_to_values = None
    range_attri = 1
    recoil_attri = 2
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GunUpgradeFeature(enum):
    UPGRADE_FEATURE_AIRDROP_TEAM_WEAPON = 'airdrop_team_weapon'
    UPGRADE_FEATURE_BASE = 'base'
    UPGRADE_FEATURE_BULLET_TRACE = 'bullet_trace'
    UPGRADE_FEATURE_CHANGE_SKYBOX = 'sky_box'
    UPGRADE_FEATURE_COLOR_PLATE = 'color_plate'
    UPGRADE_FEATURE_DYNAMIC_KULL_UI = 'kill_hud_csb_path'
    UPGRADE_FEATURE_FIRE_LIGHT = 'fire_light'
    UPGRADE_FEATURE_FIRE_TIPS = 'tip_fire'
    UPGRADE_FEATURE_FIRST_RAISE_ANIM = 'first_raise_anim'
    UPGRADE_FEATURE_FLOAT_CANNON = 'float_cannon'
    UPGRADE_FEATURE_FPS_EXECUTE = 'fps_execute_id'
    UPGRADE_FEATURE_HALL_RANDOM_ANIM = 'hall_random_emote'
    UPGRADE_FEATURE_HERO_BASE = 'hero_base'
    UPGRADE_FEATURE_HERO_EFFECT = 'hero_effect'
    UPGRADE_FEATURE_HERO_EXECUATE = 'execute_id'
    UPGRADE_FEATURE_HERO_HAND_EFFECT = 'hand_effect'
    UPGRADE_FEATURE_HERO_ISLAND_VIDEO = 'island_video'
    UPGRADE_FEATURE_HERO_SKILL_EFFECT = 'skill_effect'
    UPGRADE_FEATURE_HERO_SP_VOICE = 'hero_sp_voice'
    UPGRADE_FEATURE_HERO_ULTIMATE_APPEAR = 'ultimate_appear'
    UPGRADE_FEATURE_HERO_USE_SKILL = 'use_skill'
    UPGRADE_FEATURE_HERO_VOICE_PACKAGE = 'hero_voice_id'
    UPGRADE_FEATURE_HIGH_IRON_SIGHT = 'high_iron_sight'
    UPGRADE_FEATURE_HIGH_OPTIC = 'high_optic'
    UPGRADE_FEATURE_HIT_EFFECT = 'hit_effect'
    UPGRADE_FEATURE_INSPECT_ANIM = 'inspect_anim'
    UPGRADE_FEATURE_IRON_SIGHT = 'iron_sight'
    UPGRADE_FEATURE_KILL_EFFECT = 'kill_effect'
    UPGRADE_FEATURE_KILL_NUMBER = 'kill_num'
    UPGRADE_FEATURE_KILL_SOUND = 'kill_sound_effect'
    UPGRADE_FEATURE_KILL_TEAM_EFFECT = 'team_dead_fx'
    UPGRADE_FEATURE_KILL_UI = 'kill_hud_id'
    UPGRADE_FEATURE_KILL_UPGRADE_APPEARANCE = 'kill_upgrade_appearance'
    UPGRADE_FEATURE_LINKAGE_RAISE_ANIM = 'linkage_raise_anim'
    UPGRADE_FEATURE_NEW_APPEAR = 'new_appear'
    UPGRADE_FEATURE_NEW_SOUND = 'new_sound_effect'
    UPGRADE_FEATURE_RAISE_ANIM = 'raise_anim'
    UPGRADE_FEATURE_RECEVIER_SHOW_AMMO = 'recevier_show_ammo'
    UPGRADE_FEATURE_RELOAD_ANIM = 'reload_anim'
    UPGRADE_FEATURE_RELOAD_TRANSFORM = 'reload_transform'
    UPGRADE_FEATURE_SHOW_3P_WEAPON = 'show_3p_weapon'
    UPGRADE_FEATURE_SHOW_DUAL = 'show_dual_static_1p'
    UPGRADE_FEATURE_SKIN_PART = 'special_skin_part'
    UPGRADE_FEATURE_SPECIAL_AIRDROP = 'special_airdrop'
    UPGRADE_FEATURE_SPECIAL_SKILL = 'weapon_special_skill'
    UPGRADE_FEATURE_SPECIAL_SKILL_VIDEO = 'special_skill_video'
    UPGRADE_FEATURE_SPECIAL_SKILL_VIDEO_2 = 'special_skill_video_2'
    UPGRADE_FEATURE_TRAIL_EFFECT = 'trail_effect'
    UPGRADE_FEATURE_UNLOCK_ITEM = 'bind_items'
    UPGRADE_FEATURE_UNLOCK_ITEM_1 = 'bind_items_1'
    UPGRADE_FEATURE_UNLOCK_ITEM_2 = 'bind_items_2'
    UPGRADE_FEATURE_UNLOCK_ITEM_3 = 'bind_items_3'
    UPGRADE_FEATURE_UNLOCK_PARTS = 'unlock_part'
    UPGRADE_FEATURE_VEHICLE_BASE = 'base_vehicle_appear'
    UPGRADE_FEATURE_VEHICLE_HONK_EFFECT = 'honk_effect'
    UPGRADE_FEATURE_VEHICLE_NEW_APPEAR = 'new_vehicle_appear'
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GunUpgradeType(object):
    UPGRADE_TYPE_GUN = 1
    UPGRADE_TYPE_HERO = 2
    UPGRADE_TYPE_VEHICLE = 3

class GyroscopeCalibration(enum):
    Close = 0
    Open = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeHorizontalReverse(enum):
    Close = 0
    Open = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeMode(enum):
    AimOpen = 1
    AlwaysOpen = 0
    Never = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeModeVehicle(enum):
    Close = 0
    Open = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeSwitchMode(enum):
    AimEnd = 2
    AimStart = 1
    Lerp = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeType(enum):
    Gyroscope = 1
    GyroscopePose = 3
    PoseSensor = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class GyroscopeVerticalReverse(enum):
    Close = 0
    Open = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

HALL_EXECUTED_HERO_MODEL_YAW = 3.14
HALL_RANK_GUN_GOD_LEVEL = 10
HALL_SPACE_CAMERA_LOCK_REASON_HALL_CALCULATION = 100
HEARTBEAT_SCAN_CDTIME = 6.0
HEARTBEAT_SCAN_DELAY_TIME = 1.0
HEARTBEAT_SCAN_ONCETIME = 3
HEARTBEAT_SCAN_ONCE_POINT_EXIST = 2.5
HEARTBEAT_SCAN_WAITTIME = 3.8
HERO_AUDIO_DLC_ID_PACK = 'dlcid_pack_4003'
HERO_SKIN_DETAIL_OPEN = True
HIDDEN_REASON_3P_EQUIP = 77
HIDDEN_REASON_AIRPLANE = 8
HIDDEN_REASON_AIRSHIP = 76
HIDDEN_REASON_AOI = 43
HIDDEN_REASON_BACK = 38
HIDDEN_REASON_BOMB = 4
HIDDEN_REASON_BOMB_ADVANCE = 52
HIDDEN_REASON_CALCULATION = 25
HIDDEN_REASON_CHANGEWEAPON = 3
HIDDEN_REASON_CHAOS = 54
HIDDEN_REASON_CLAN_MANAGE = 66
HIDDEN_REASON_CLIENT_BATCH = 15
HIDDEN_REASON_CLIMB_LADDER = 21
HIDDEN_REASON_COMMON = 1
HIDDEN_REASON_COMMON_SHOW = 37
HIDDEN_REASON_CONFIG = 40
HIDDEN_REASON_DEAD = 2
HIDDEN_REASON_DECAL = 33
HIDDEN_REASON_DLC_NODE = 39
HIDDEN_REASON_DRONE = 57
HIDDEN_REASON_DUAL_MUTEX = 50
HIDDEN_REASON_DYING = 5
HIDDEN_REASON_EMOTE = 47
HIDDEN_REASON_EMOTE_PROCESS = 72
HIDDEN_REASON_EVA_MONSTER = 69
HIDDEN_REASON_EXECUTE = 53
HIDDEN_REASON_FLIP_ROLL = 75
HIDDEN_REASON_FOLLOW_MODEL = 60
HIDDEN_REASON_FOR_FPS = 11
HIDDEN_REASON_FOR_TPS = 10
HIDDEN_REASON_GACHA = 51
HIDDEN_REASON_GAMEPAD = 55
HIDDEN_REASON_GAME_LOGIC = 49
HIDDEN_REASON_GHOST = 13
HIDDEN_REASON_GUNSMITH_CACHE = 9
HIDDEN_REASON_GUN_DIY_ANIM = 70
HIDDEN_REASON_GUN_LOADING = 28
HIDDEN_REASON_GUN_OVERVIEW = 46
HIDDEN_REASON_GUN_PART = 16
HIDDEN_REASON_GUN_PART_MUTEX = 22
HIDDEN_REASON_GUN_PREPARING = 34
HIDDEN_REASON_GUN_SMITH = 61
HIDDEN_REASON_HEAD_MODEL = 41
HIDDEN_REASON_HERO_LIST = 67
HIDDEN_REASON_INFO_CHAOS = 59
HIDDEN_REASON_INTRO = 56
HIDDEN_REASON_JUMP = 36
HIDDEN_REASON_LASER_EQUIPPED = 71
HIDDEN_REASON_LEVEL_TASK = 31
HIDDEN_REASON_LIGHT_ATTACK = 29
HIDDEN_REASON_LINKAGE = 64
HIDDEN_REASON_MALL = 35
HIDDEN_REASON_NOT_CHOOSE_HERO = 20
HIDDEN_REASON_PASS_BATTLE = 45
HIDDEN_REASON_PEEKABOO_MORPH = 68
HIDDEN_REASON_RANK = 30
HIDDEN_REASON_REPLAY = 14
HIDDEN_REASON_REPLAY_ROOM = 44
HIDDEN_REASON_SHOOTING_RANGE_CHALLENGE = 65
HIDDEN_REASON_SPELL = 19
HIDDEN_REASON_SPIRIT = 73
HIDDEN_REASON_SP_WEAPON = 62
HIDDEN_REASON_STROP = 24
HIDDEN_REASON_STROP_JUMP = 1
HIDDEN_REASON_SWIM = 32
HIDDEN_REASON_TALENT = 18
HIDDEN_REASON_THRUSTER_PACK = 74
HIDDEN_REASON_UI_COMMON1 = 63
HIDDEN_REASON_UI_MUTEX = 48
HIDDEN_REASON_VEHICLE = 17
HIDDEN_REASON_WAREHOUSE = 26
HIDDEN_REASON_WATCH = 7
HIDDEN_REASON_WEAPONPART_BANNED = 6
HIDDEN_REASON_WEAPON_BY_CUE = 27
HIDE_TOPLOGO_TIME_FOR_DETH = 10
HIGH_SKY_PARA_CLIENT_FIRST = True
HIGH_SKY_PARA_HEIGHT_LIMIT = 7
HIGH_SKY_PARA_HEIGHT_LIMIT_FOR_CLOSE = 3
HIGH_SKY_PARA_MIN_SPEED_Z = 8
HIGH_SKY_SPEED_Y_LIMIT = -2.0
HOLOGRAPHIC_HIT_EFFECT_DURATION = 1.0
HOLOGRAPHIC_STAGE_ONE_DURATION = 1.0
HOLOGRAPHIC_STAGE_TWO_DURATION = 1.0
HOTSPOT_MATCH_ID = 1100
HUDSCENECOPY_REASON_COMMON = 1
HUDSCENECOPY_REASON_SHADOW_FIELD = 3
HUDSCENECOPY_REASON_TEAMMATE_XRAY = 2
class HallLevel(enum):
    LEVEL_ACT_GUN_SKIN = 18
    LEVEL_ACT_LIGHT_AVATAR = 21
    LEVEL_ACT_LIGHT_WEAPON = 20
    LEVEL_COMMON_SHOW = 12
    LEVEL_GACHA_SHOW = 13
    LEVEL_GRAND_THEFT_OPEN_BOX = 71
    LEVEL_GRAND_THEFT_RANK = 70
    LEVEL_GUN_BACKPACK = 5
    LEVEL_GUN_SHOW = 6
    LEVEL_GUN_SHOW_NEW = 28
    LEVEL_HALL_EXECUTE_SHOW = 97
    LEVEL_HALL_GUN_FEATURE = 171
    LEVEL_HALL_LIGHT_AVATAR = 16
    LEVEL_HALL_LIGHT_AVATAR_WAREHOUSE = 178
    LEVEL_HALL_LIGHT_WEAPON = 15
    LEVEL_HALL_LIGHT_WEAPON_MALL = 100
    LEVEL_HALL_LIGHT_WEAPON_SIGHT = 155
    LEVEL_HALL_MALL = 8
    LEVEL_HALL_PEAK_FAME = 198
    LEVEL_HALL_WAREHOUSE = 2
    LEVEL_HALL_WAREHOUSE_NEW = 89
    LEVEL_HALL_WAREHOUSE_TRAIL = 91
    LEVEL_LBS_GUN_REFIT = 17
    LEVEL_MAIN_HALL = 1
    LEVEL_PASS = 14
    LEVEL_PERSONAL_SPACE = 7
    LEVEL_RANK = 10
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HallWeaponType(enum):
    Default = 0
    Feature = 4
    Gacha = 3
    GunSmith = 1
    Mall = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HeartbeatSpellState(enum):
    Empty = 0
    Spelling = 1
    Waiting = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HeirloomAction(enum):
    Inspect = 2
    Melee = 0
    Raise = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HeroWindowType(enum):
    ACHIEVEMENT = 5
    ACTION = 4
    Execution = 2
    MVP = 3
    OVERVIEW = 7
    STORY = 6
    Skin = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HitFeedbackColor(enum):
    Green = 1
    Red = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HitNoticeMode(enum):
    Mode_2D = 1
    Mode_3D = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class HotSpotMainUIStyle(enum):
    Version_1 = 1
    Version_2 = 2
    Version_3 = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

ICEWOMAN_EFFECT_ID = 297
ICEWOMAN_EFFECT_TALENT_ID = 2202
ICEWOWAN_EXTRA_MAX_ARMOR_EFFECT_ID = 298
IG_CHAT_TEXT_TRANSLATE = True
INSPECTION_LONG_TOUCH_TIME = 0.5
INVITE_JOINTEAM_CD = 5
IOS_PERMISSION_CAMERA = 'CAMERA'
IOS_PERMISSION_RECORD = 'RECORD'
IOS_PERMISSION_SPEECH = 'SPEECH'
IOS_PERMISSION_STORAGE = 'STORAGE'
class IconTextureType(enum):
    CDNTexture = 3
    CDNVideo = 5
    DLCDefaultTexture = 4
    DLCTexture = 2
    DOWNLOAD_CDN_RES_NOT_READY = 900021
    FPTexture = 6
    NONE = 0
    Texture = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class IgChatTextId(enum):
    TEXT_ID_CASH = 1
    TEXT_ID_ITEM_ID = 5
    TEXT_ID_MEDICINE = 2
    TEXT_ID_THROWABLE_WEAPON = 3
    TEXT_ID_WEAPON = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

JUMP_DOWN_ACC = -10
JUMP_FALL_BLEND_TIME_FACTOR = 4
JUMP_MAX_HORIZONTAL_LIMIT = 100
JUMP_MAX_SPEED_LIMIT = 3.1
JUMP_UP_ACC = -13
JUMP_UP_MAXTIME = 0.45
KEYWORD_HOUSE_RANGE_TRIGGER = 'houseRangeTrigger'
KEYWORD_INDOOR_TRIGGER = 'indoorTrigger'
KILL_RIDICULE_SWITCH_OPEN = False
KILL_RIDICULE_TIME = 3
LANG_ARABIA = 'ar'
LANG_BENGALESE = 'bn'
LANG_CHINESE = 'zh'
LANG_CHINESE_FAN = 'tw'
LANG_ENGLISH = 'en'
LANG_FRANCE = 'fr'
LANG_GERMANY = 'de'
LANG_INDONESIA = 'in'
LANG_JAPANESE = 'ja'
LANG_MELAYU = 'ms'
LANG_PORTUGAL = 'pt'
LANG_RUSSIA = 'ru'
LANG_SPAIN = 'es'
LANG_THAILAND = 'th'
LANG_TURKISH = 'tr'
LANG_VIETNAM = 'vi'
LEGEND_RANK_LEVEL = 25
LIGHT_ATTACK_CIRCLE_RANGE = 100
LIGHT_ATTACK_COUNTDOWN = 90
LIGHT_ATTACK_HEIGHT_DOWN = 50
LIGHT_ATTACK_HEIGHT_TOP = 150
LINKAGE_GAME_MODE_VISIBLE_ALLOW = False
LITI_ITEM_ID = 278
LITI_MODEL_ID = 3953
LOOK_AROUND_CAMERA_SWITCH = True
class LayoutShareType(enum):
    AIR = 'AIR'
    HUD1 = 'HUD1'
    HUD2 = 'HUD2'
    HUD3 = 'HUD3'
    MOTORBIKE1 = 'MOTORBIKE1'
    MOTORBIKE2 = 'MOTORBIKE2'
    MOTORBIKE3 = 'MOTORBIKE3'
    PILOT = 'PILOT'
    PILOT2 = 'PILOT2'
    PILOT3 = 'PILOT3'
    SENS = 'SENS'
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class LimitYuanbaoBanUseWindowKey(enum):
    ClanCreate = 'ClanCreate'
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class LoadingBarCountDownTxtType(enum):
    Percent = 1
    Second = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

MAGIC_BULLET_CHECK_INTERVAL = 0.1
MALL_DLC_AUTO_DOWNLOAD_ITEM_CAL_INTERVAL = 0.1
MALL_DLC_AUTO_DOWNLOAD_ITEM_INTERVAL = 1.0
MALL_MODEL_BOUND_LENGTH_BASE = 1.25
MALL_MODEL_MAX_SCALE = 1.75
MALL_MODEL_YAW_BASE = 0.785
MALL_ROLL_LIMITED_MAX_SPEED = 50.0
MALL_ROLL_LIMITED_MIN_SPEED = 20.0
MALL_ROLL_LIMITED_ONE_DURATION = 0.3
MALL_ROLL_LIMITED_TWO_DURATION = 0.3
MALL_ROLL_NOCYCLE_MAX_SPEED = 10.0
MALL_ROLL_NOCYCLE_MIN_SPEED = 1.0
MALL_ROLL_NOCYCLE_STAGE_ONE_DURATION = 2.0
MALL_ROLL_NOCYCLE_STAGE_TWO_DURATION = 2.0
MALL_ROLL_PROTECT_TIME = 30.0
MARK_BORN_ANIM_DURATION = 0.3
MARK_CAMERA_HIT_MAX_DISTANCE = 165
MARK_CAMERA_HIT_MAX_OPACITY = 255
MARK_CAMERA_HIT_MIN_DISTANCE = 30
MARK_CAMERA_HIT_MIN_OPACITY = 50
MARK_ENEMY_FADEIN_TIME = 0.05
MARK_ENEMY_FADEOUT_TIME = 1
MARK_ENEMY_SHOW_TIME = 2.0
MARK_FOV_DISTANCE = 30
MARK_FOV_DISTANCE_ROOM = 30
MARK_MAX_OPACITY = 1.0
MARK_MAX_OPACITY_AIRPLANE = 1.0
MARK_MAX_SCALE = 1
MARK_MIN_OPACITY = 0.39215686274509803
MARK_MIN_OPACITY_AIRPLANE = 1.0
MARK_MIN_OPACITY_ROOM = 0.15
MARK_MIN_SCALE = 0.9
MARK_OPACITY_IN_ADS = 66
MARK_OPACITY_IN_ADS_TEAMMATE_TOPLOGO = 150
MARK_VISIBLE_DISTANCE = 1000
MARK_VISIBLE_DISTANCE_ROOM = 200
MAX_MARK_VISIBLE_DISTANCE = 1000
MAX_PITCH_FACTOR = 1.25
MAX_RECOMMEND_FRIEND_COUNT = 30
MAX_RECRUIT_MESSAGE = 15
MAX_TACTICAL_ENERGY_LEVEL = 6
MIN_PITCH_FACTOR = -0.6
MOBA_CALCULATION_DELAY_SPEED = 0.5
MOBA_CALCULATION_DELAY_TIME = 2.0
MONITOR_MISSILE_TURN_VIEW_SENSITIVITY = 0.6
MOUSE_HOVER_TEXTURE_1 = 14328
MOUSE_HOVER_TEXTURE_2 = 13202
MOUSE_HOVER_TEXTURE_3 = 14329
MOUSE_HOVER_TEXTURE_4 = 13204
MOUSE_HOVER_TEXTURE_5 = 13205
MOUSE_HOVER_TEXTURE_6 = 13206
MOUSE_HOVER_TEXTURE_7 = 14330
MOUSE_HOVER_TEXTURE_8 = 13208
MOUSE_HOVER_TEXTURE_9 = 14134
MOVE_DIRECTION_ONLY_DYING = True
class MainUIType(enum):
    HotSpot = 2
    Moba = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MapCenterTickMode(enum):
    ROTATE_MAP = 0
    ROTATE_TAG = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MapTagType(enum):
    ALTAR = 27
    AirDrop = 14
    AirDropShop = 7
    AirlineArrow = 2
    CenterTag = 5
    ChaosUav = 20
    Crack = 18
    EnergyStronghold = 19
    EvaMonster = 26
    Hunt = 8
    LightAttackMark = 17
    MapText = 1
    Mission = 13
    Radar = 9
    Remind = 11
    RobotDebug = 3
    Shop = 16
    TalentMark = 15
    TeammateMark = 12
    TeammateTag = 6
    Uav = 4
    ValDrone = 23
    Vehicle = 10
    ZOMBIE_WAVE = 28
    ZombieNeedle = 21
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MedExpandDir(enum):
    Right = 1
    UP = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MessageSource(enum):
    MINE_TALK = 1
    MINE_TALK_VOICE = 3
    OTHER_TALK = 2
    OTHER_TALK_VOICE = 4
    SYSTEM = 5
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MobaDriveMode(enum):
    Drive_Mode_1 = 1
    Drive_Mode_2 = 2
    Drive_Mode_3 = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MobaMainUIStyle(enum):
    Version_1 = 1
    Version_2 = 2
    Version_3 = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ModelHipDirection(enum):
    B = 1
    F = 0
    LB = 4
    LF = 2
    RB = 5
    RF = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ModelPoseType(enum):
    Crouch = 1
    Dash = 7
    Jump = 2
    Ladder = 6
    Prone = 4
    Slide = 3
    Stand = 0
    Swim = 5
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MoveDirection(enum):
    Backward = 2
    Forward = 8
    Idle = 0
    Left = 4
    LeftBackward = 1
    LeftForward = 7
    Right = 6
    RightBackward = 3
    RightForward = 9
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MoveRotationMode(enum):
    FollowFace = 0
    FollowJoystick = 1
    LockFace = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MoveSpeedLevel(enum):
    Idle = 0
    Jog = 2
    KnockDown = 5
    Sprint = 3
    SuperSprint = 4
    Walk = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MoveStartDir(enum):
    MoveB = 3
    MoveF = 0
    MoveLB = 4
    MoveLF = 1
    MoveRB = 5
    MoveRF = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class MpFpsAction(enum):
    DropWeapon = 4
    Emote = 8
    Fire = 1
    Idle = 0
    Inspection = 7
    Melee = 6
    RaiseWeapon = 3
    Rechamber = 5
    Reload = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

NEW_PLAYER_GACHA_CLS_NAME = 'new_player_gacha_window.NewPlayerGachaWindow'
NODE_ACTIVATED_SIGNAL = 32777
NODE_DEACTIVATED_SIGNAL = 32778
NODE_PARABOLA_SIGNAL = 32787
NODE_TRANSITION_EXCUTE_SIGNAL = 32797
NORMAL_PITCH_FACTOR = 0.4
OCCUPY_ITEM_MARK_SHOW_DISTANCE = 150
OCCUPY_ITEM_MARK_SHOW_DISTANCE_ENEMY = 100
OCCUPY_ITEM_MARK_SHOW_ENEMY_TIME = 10
OG_CREATE_ROLE_MODEL_INIT_YAW = 2.0
OG_HERO_SELECT_MODEL_INIT_YAW = 2.0
OPACITY_REASON_ADS = 1
OPACITY_REASON_BIGMAP = 2
OPACITY_REASON_INSPECTION = 0
OPEN_LIKE_BUTTON = True
OPEN_NGP_WINDOW = True
OPEN_PARACHUTE_ACCELERATE = 15.0
OPTIC_FADE_TIME = 0.13
class OperationFireModeR(enum):
    FIX = 2
    FOLLOW = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class OperationMoveAndRFireMode(enum):
    BtnMoveBtnFire = 2
    PanelMoveBtnFire = 0
    PanelMovePanelFire = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class OperationMoveMode(enum):
    JOYSTICK = 2
    SCREEN = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

PAPER_GUN_ID = 43001
PARACHUTE_ATTACH_EFFECT_FOR_SCRIPT = True
PARACHUTE_CAN_SHOOT_SPEED_THRESHOLD = 60
PARACHUTE_FALL_ACTION_CHANGE_THRESHOLD = 20
PARACHUTE_FOLLOWER_NO_ATTACH = False
PARACHUTE_FORWARD_ACCELERATION = 10
PARACHUTE_FREEFALLWEAPON_SWITCH = True
PARACHUTE_MAX_MOVE_Z = 22.22222222222222
PARACHUTE_MAX_Y = 12.5
PARACHUTE_MIN_Y = 4.444444444444445
PARACHUTE_NORMAL_Y = 10.0
PARACHUTE_ROTATE_PITCH_SPEED = 0.3141592653589793
PARACHUTE_ROTATE_ROLL_SPEED = 0.6981317007977318
PARACHUTE_ROTATE_YAW_SPEED = 1
PARACHUTE_SPEED_X_FACTOR_FOR_FPS = 8
PARTICLE_SHIELD_SLIDE_EXTRA_SPEED_RATIO = 0.5
PAYMENT_BUY_LIMIT_DURATION = 300
PERSONAL_CARD_MVP_NAME_SIZE = 32
PERSONAL_CARD_MVP_TEAM_ICON_COLOR = '#D0D0D2'
PERSONAL_CARD_MVP_TEAM_NAME_SIZE = 26
PHYSICS_AIR_DROP_BOX = 17
PHYSICS_BULLET = 23
PHYSICS_CAMERA = 11
PHYSICS_CHARCTRL = 30
PHYSICS_COMMON_OBSTACLE = 2
PHYSICS_DOOR = 26
PHYSICS_DROP_ITEM = 24
PHYSICS_GHOST = 1
PHYSICS_GLASSWALL = 3
PHYSICS_NOTHING = 0
PHYSICS_OBSTACLE_QUERY = 4
PHYSICS_PARTICLE_SHIELD = 12
PHYSICS_ROOM_TRIGGER = 14
PHYSICS_SELF = 31
PHYSICS_SELF_TRIGGER = 25
PHYSICS_SHOOT_TEST = 19
PHYSICS_SHOOT_VERIFY = 16
PHYSICS_SHRIKER = 32
PHYSICS_THROWN = 15
PHYSICS_THROWN_TRIGGER = 13
PHYSICS_TREES = 18
PHYSICS_TRIGGER = 21
PHYSICS_VEHICLE = 27
PHYSICS_VISIBLE_OBSTACLE_QUERY = 5
PHYSICS_WATER = 29
PLACE_ENTITY_DISTANCE = 30
PLAYER_ALBUM_MESSAGE = '相册留言'
PLAYER_CHARCTRL_HALFHEIGHT = 0.4
PLAYER_CHARCTRL_RADIUS = 0.5
PLAYER_CHARCTRL_TPS_RADIUS = 0.4
PLAYER_LEAVE_MESSAGE = '玩家留言'
PLAYER_MESSAGE = '个人宣言'
PLAYER_NAME_CREATE = '角色创建'
PLAYER_NAME_MODIFY = '角色改名'
PLAYER_REPLY_MESSAGE = '回复留言'
PRINT_JOYSTICK_SHAKE_VALUE = False
class PanpanAction(enum):
    End = 2
    Idle = 3
    Loop = 1
    Raise = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class PanpanLoopAction(enum):
    Accelerate = 2
    Normal = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ParachuteJumpBtnState(enum):
    Cinematics = 1
    CloseParachute = 6
    End = 7
    HighSkyOpen = 8
    LeaveAirplane = 3
    LeaveTrainerAirplane = 9
    LeaveTrainerPara = 10
    OpenParachute = 5
    Preview = 2
    WaitOpen = 4
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class PersonalCardSource(SlotsEnum):
    CHAT = 4
    CLAN = 18
    COMBAT_HISTORY_HotSpot = 17
    COMBAT_HISTORY_Moba = 15
    COMBAT_HISTORY_SquadFight = 16
    FRIEND = 0
    FRIEND_RECENT = 1
    FRIEND_RECOMMEND = 3
    FRIEND_SEARCH = 2
    INVITE_CLAN = 7
    INVITE_FRIEND = 5
    INVITE_RECENT = 6
    MVP_HotSpot = 10
    MVP_Moba = 8
    MVP_SquadFight = 9
    SELF = 19
    SETTLEMENT_DETAILS_HotSpot = 14
    SETTLEMENT_DETAILS_Moba = 12
    SETTLEMENT_DETAILS_SquadFight = 13
    SETTLEMENT_TEAM = 11

class PopupLevel2WindowBtnType(enum):
    NoButton = 1
    OneButton = 2
    TwoButton = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class PreScaleWindowState(enum):
    CanBuy = 1
    CanGet = 3
    Got = 4
    WaitForGetReward = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class PrizeLevel(enum):
    Medium = 2
    Super = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ProneState(enum):
    Default = 0
    EnterProne = 1
    ExitProne = 3
    Proning = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

RANDOM_AIRCRAFT_SKIN = 6210000011
RANDOM_DEATH_BOX = 6060000100
RANDOM_MUSIC = 6100000050
RANDOM_SKYDIVE_SKIN = 6190000011
RANDOM_TRAILING = 6090000000
RELAY_STATE_KEY_DYING_MOVE = 'DyingMove'
RENDER_SET_DEFAULT = 0
RENDER_SET_HUD_SIGHT = 412316860416
RENDER_SET_SHADOW_PROXY = 34359738368
RENDER_STENCIL_DIY1 = 32
RENDER_STENCIL_DIY2 = 64
RENDER_STENCIL_DIY3 = 96
RENDER_STENCIL_DIY4 = 128
RENDER_STENCIL_DIY5 = 160
RENDER_STENCIL_DIY6 = 192
RENDER_STENCIL_ROLE = 224
REPLAY_NEED_SPECTATOR_OPTIMIZE_ENABLE = True
ROOM_MESSAGE = '房间公告'
ROOM_NAME = '房间名称'
ROOM_REDPACK_EXPLAIN = '房间红包描述'
ROTATE_CHAR_HEIGHT = 0.5
ROTATE_CHAR_LENGTH = 1.8
ROTATE_CHAR_WIDTH = 0.5
class RaceWindowKey(enum):
    ALL_RACES = None
    MY_RACES = None
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class RankingWindowTab(enum):
    BattleRoyale = 100
    GunGod = 300
    Peak = 1018
    ShootingRange = 400
    SquadFight = 200
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class RoomTab(enum):
    TAB_ADD_FRIEND = 1
    TAB_CHAT = 2
    TAB_KICK_MEMBER = 4
    TAB_MEMBER_INFO = 10
    TAB_MUTE_MEMBER = 9
    TAB_SWAP_SLOT = 3
    TAB_SWAP_TO_TEAM = 7
    TAB_SWAP_TO_WATCH = 6
    TAB_TRANSFER_ROOMOWNER = 5
    TAB_UNMUTE_MEMBER = 8
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

SCREEN_SIZE_DIST_AVATAR_SCALE_FACTOR = 2.0
SELF_TRIGGER_RADIUS = 2
SHOOTINGRANGE_CHALLENGE_OPEN = True
SHOOTINGRANGE_MATCH_ID = 11
SHOP_MARK_CAMERA_HIT_MAX_DISTANCE = 165
SHOP_MARK_CAMERA_HIT_MAX_OPACITY = 255
SHOP_MARK_CAMERA_HIT_MIN_DISTANCE = 30
SHOP_MARK_CAMERA_HIT_MIN_OPACITY = 100
SHOP_MARK_FOV_DISTANCE = 10
SHOP_MARK_MAX_OPACITY = 0.39215686274509803
SHOP_MARK_MIN_OPACITY = 1.0
SHOP_MARK_SHOW_DISTANCE = 50
SHOP_MARK_VISIBLE_DISTANCE = 50
SHOW_DRAW_HOUSE_SHOOT = False
SHOW_NODE_HOVER_SOUND_ID = 1025
SHOW_PLAYER_NATIONAL_FLAG_CARD = True
SHOW_PLAYER_NATIONAL_FLAG_COMBAT = True
SOUND_DISAPPEAR_EVENT_STR = 'sound_event_disappear'
SOUND_EMITTER_OBSTRUCT_OPEN = True
SOUND_EVENT_STR = 'sound_event'
SOUND_EVENT_TYPE_CLICK = 1
SOUND_EVENT_TYPE_CLOSE_UI = 3
SOUND_EVENT_TYPE_SHOW_UI = 2
SOUND_GAME_STATE_INGAME = 'Ingame'
SOUND_GAME_STATE_OUTGAME = 'Outgame'
SOUND_GAME_STATE_SETTLE = 'Settlement'
SOUND_INGAME_BNK_FILE = 'music_ingame_basic_m.bnk'
SOUND_INGAME_GRAND_THEFT_BNK_FILE = 'music_ingame_payday_prepare.bnk'
SOUND_INGAME_ZOMBIE_BNK_FILE = 'music_ingame_xuejing_prepare.bnk'
SOUND_INGAME_ZOMBIE_BNK_FILE_2 = 'music_ingame_xuejing_skydiving.bnk'
SOUND_OUTGAME_BNK_FILE = 'music_outgame_basic_m.bnk'
SOUND_OUTGAME_GRAND_THEFT_BNK_FILE = 'music_ingame_payday_victory.bnk'
SPELL_ID_UAV = 19
SPELL_ID_WALL_BOMB = 227
SQUADFIGHT_MATCH_ID = 1200
SQUADFIGHT_MATCH_ID_RANK = 1300
SQUAD_EMOTE_ICON = 19315
SQUAD_FIGHT_ROUND_SETTLE_CALCULATION_DELAY = 1
SQUAD_FIGHT_ROUND_SETTLE_CALCULATION_DELAY_AFTER_WATCH = 1
SQUAD_FIGHT_WATCH_LAST_KILL = 4
SQUAD_FIGHT_WATCH_LAST_KILL_AFTER_WATCH = 3.5
SQUAD_FIGHT_WATCH_TEAMMATE_DELAY_TIME = 3
SR_CHANGE_MINI_MAP_SCALE_DURATION = 1
START_BTN_CSB_PATH = 'UIScript/node_og_hall_us4_start.csb'
STEALTH_MATERIAL_PATH = 'ShaderGraph/material/PBR0_IBL_Transparent'
STROP_LEAVE_DIRECTION_NORMAL = True
STROP_LEAVE_SPEED = 10.0
STROP_SPEED = 15.0
STROP_VERTICAL_JUMP_OFF_SPEED_Y = 1.0
STR_ROTATE_WITH_IMAGE_NODE = 'RotateWithImageNode'
SUPER_LEGEND_RANK_LEVEL = 30
SURVEY_INTERVAL = 604800
SWITCH_QUICK_MED_SOUND_ID = 1025
SYSTEM_SIGNAL_BASE = 32767
class SceneNodeNodeType(enum):
    Connect = 1
    Follow = 2
    Independent = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SceneNodeTransType(enum):
    Entity = 0
    World = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SelfDefinePcKeyTag(enum):
    ReplayRoomGod_Backward = 2
    ReplayRoomGod_Down = 6
    ReplayRoomGod_Forward = 1
    ReplayRoomGod_Left = 3
    ReplayRoomGod_ObserverSetting = 9
    ReplayRoomGod_Right = 4
    ReplayRoomGod_Setting = 7
    ReplayRoomGod_TeamList = 8
    ReplayRoomGod_Up = 5
    ReplayRoomSetting_CameraSwitch = 20
    ReplayRoomSetting_FreeCameraOp = 27
    ReplayRoomSetting_FreeCameraSpeedDown = 29
    ReplayRoomSetting_FreeCameraSpeedUp = 28
    ReplayRoomSetting_KillKing = 21
    ReplayRoomSetting_Nearest = 22
    ReplayRoomSetting_NearestFiring = 23
    ReplayRoomSetting_ShowWeaponInfo = 26
    ReplayRoomSetting_Toplogo = 25
    ReplayRoomSetting_Xray = 24
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SensiSwitchMode(enum):
    ADS_B = 1
    ADS_E = 2
    ADS_M = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ServerState(object):
    Busy = 3
    Free = 1
    Full = 4
    Normal = 2
    Stop = 5

class ShootingRangeMainUIStyle(enum):
    Version_1 = 1
    Version_2 = 2
    Version_3 = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SigninState(enum):
    REISSUE = 2
    SIGNED = 1
    TIME_UNREACH = 4
    UNSIGNIN = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SingleShotGunFireMode(enum):
    OneShot = 1
    RunningShot = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SingleShotOperateMode(enum):
    FIRE_CLICK = 2
    FIRE_HOLD = 1
    FIRE_RELEASE = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SlotsEnum(object):

class SoundNoticeMode(enum):
    HUD = 2
    MINIMAP = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class SpaceGlobalInfo(enum):
    AdRecord = 3
    MobaDeathRebornTips = 4
    MovingPlatform = 2
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

SprintMoveSidelingRadian = 0.5236
class StateRelationship(enum):
    AccelerateRing = 69
    BLEACH_XULIZHAN = 87
    BeExecuted = 50
    BlastBomb = 91
    BleachChongci = 82
    ChargeJump = 63
    ChargeJumpAir = 66
    Climb = 10
    ClimbLadder = 32
    ClimbWall = 79
    CommonTpsSkill = 67
    Cross = 23
    Crouch = 6
    DancingCure = 71
    DriveVehicle = 33
    DropWeapon = 21
    DualFire = 57
    DualGun = 52
    DualReload = 54
    DualReloadEnd = 56
    DualReloading = 55
    Emote = 51
    EnterAds = 19
    EnterProne = 27
    EnvySin = 88
    Execution = 49
    ExitProne = 28
    Fire = 12
    Fly = 83
    Grapplinghook = 68
    GunInspection = 44
    GunRefit = 30
    HighFall = 45
    Idle = 1
    Inspirator = 46
    Item = 16
    Jog = 3
    Jump = 8
    KatyaDash = 80
    KickUp = 65
    KnockDown = 11
    LeanOutVehicle = 34
    LeftHandSpecialWeapon = 86
    LeftShield = 64
    LeftXDroid = 62
    Medicine = 60
    Melee = 29
    MeleeAttack = 39
    MovingShield = 31
    OnVehicle = 7
    PanPan = 78
    Parachute = 89
    PickUp = 18
    PortableEquipment = 53
    PreVehicle = 90
    Prone = 26
    RaiseLeftHandWeapon = 25
    RaiseWeapon = 20
    Rechamber = 22
    Reload = 13
    ReloadEnd = 43
    Reloading = 42
    RescueOther = 35
    SamuraiBlock = 58
    SamuraiSprint = 59
    ScanCore = 36
    Skill = 24
    SkillCantAir = 48
    SkillCantProne = 41
    SkillWeaponDrop = 38
    SkillWeaponRaise = 37
    Slide = 9
    SpellOnThrusterPack = 85
    SpikeTransfer = 70
    Spirit = 81
    Sprint = 4
    Strop = 17
    SuperSprint = 5
    Swim = 47
    ThrowableWeaponLeft = 15
    ThrowableWeaponRight = 14
    ThrusterPack = 84
    TripleShot = 61
    Walk = 2
    Xdroid = 40
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class StateRelationshipResult(enum):
    Break = 1
    Cancel = 2
    Coexist = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class StrongholdState(object):
    STATE_BLUE = 2
    STATE_LOCK = 5
    STATE_RED = 3
    STATE_WHITE = 1
    STATE_YELLOW = 4

TACH_POINT_ANIM_CAMERA = 'HP_Camera'
TACH_POINT_CHARGER_CHARGER = 'HP_mag_attach'
TACH_POINT_GUN_CHARGER = 'HP_mag_attach'
TACH_POINT_GUN_HANGINGS = 'HP_cosmetic'
TACH_POINT_GUN_LEFTHAND = 'HP_Hand_Left_IK'
TACH_POINT_GUN_RIGHTHAND = 'HP_gun'
TACH_POINT_GUN_RIGHTHAND_ANIM = 'HP_gun_1'
TACH_POINT_GUN_SIGHT = 'HP_sight'
TACH_POINT_GUN_WEAPON = 'HP_Hand_Left_IK'
TACH_POINT_HAND_ANIM_WEAPON = 'tag_weapon'
TACH_POINT_HAND_CAMERA = 'tag_camera_scripted'
TACH_POINT_HAND_CHARGER_NEW = 'HP_Hand_D_new'
TACH_POINT_HAND_CHARGER_OLD = 'HP_Hand_D_old'
TACH_POINT_HAND_LEFTHAND = 'WL'
TACH_POINT_HAND_RIGHTARM = 'Bip001 R UpperArm'
TACH_POINT_HAND_RIGHTHAND = 'WR'
TACH_POINT_HAND_WEAPON = 'WL'
TACH_POINT_ITEM_HAND = 'HP_Hand'
TACH_POINT_LASER_FX = 'HP_laser_attach_fx'
TALENT_CORE_COMBAT_ITEM_ID = 145
TALENT_CRISIS_MAX_DISTANCE = 400
TALENT_FEEL_SURMOUNT1_CD = 10
TALENT_FEEL_SURMOUNT1_DURATION = 3
TALENT_RADAR_MAX_DISTANCE = 200
TEAMMATE_MARK_CAMERA_HIT_MAX_DISTANCE = 200
TEAMMATE_MARK_CAMERA_HIT_MAX_OPACITY = 255
TEAMMATE_MARK_CAMERA_HIT_MIN_DISTANCE = 50
TEAMMATE_MARK_CAMERA_HIT_MIN_OPACITY = 180
TEAMMATE_MARK_CAMERA_HIT_MIN_OPACITY_ITEM = 120
TEAMMATE_MARK_FOV_DISTANCE = 30
TEAMMATE_MARK_LINE_MAX_DISTANCE = 10
TEAMMATE_MARK_LINE_MAX_LENGTH = 20
TEAMMATE_MARK_LINE_MIN_DISTANCE = 0
TEAMMATE_MARK_LINE_MIN_LENGTH = 45
TEAMMATE_MARK_MAX_OPACITY = 1.0
TEAMMATE_MARK_MIN_OPACITY = 0.7843137254901961
TEAMMATE_MARK_VISIBLE_DISTANCE = 200
THANKS_FLAG_LIVE_TIME = 5
THANKS_TIPS_ID_CALCULATION = 552
THANKS_TIPS_ID_IG = 551
TIMEOUT_FOR_REFUSE_AGAIN = 20
TIMEOUT_FOR_REFUSE_HALL_TEAM = 20
TOPLOGO_CSB_FILE = 'UIScript/node_ig_stronghold_name.csb'
TOPLOGO_CSB_FILE_PC = 'UIScript/node_ig_stronghold_name_pc.csb'
TOTAL_TEAMMATE_NUMBER = 4
TPS_IDLE_GRAPH = 'TPS/Locomotion/tps_idle.graph'
TPS_IDLE_GRAPH_1 = 'TPS/Locomotion/tps_idle_1.graph'
TPS_IDLE_GRAPH_2 = 'TPS/Locomotion/tps_idle_2.graph'
TURN_MODE_DIS_ACCEL_DIS_MAX = 200
TURN_MODE_DIS_ACCEL_DIS_MIN = 10
TURN_MODE_DIS_MAX_WAIT_DURATION = 0.5
TURN_MODE_SPEED_ACCEL_MAX_DIS = 100
TURN_MODE_SPEED_ACCEL_MIN_DIS = 5
class TeamInfoState(enum):
    Dead = 2
    Driving = 6
    KnockDown = 3
    Normal = 30
    Offline = 1
    OnAircraft = 4
    OnVehicle = 7
    Parachute = 5
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class TeammateColor(enum):
    Blue = 3
    CYAN = 5
    Green = 2
    Purple = 4
    Yellow = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class TechState(enum):
    TechState_Burnt = 4
    TechState_DistanceEnemy = 20
    TechState_Edgeline = 9
    TechState_Frozen = 3
    TechState_HighLightXray = 21
    TechState_Highlight = 5
    TechState_Normal = 0
    TechState_Xray = 6
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class ThrowExpandDir(enum):
    Right = 1
    UP = 0
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class TriggerAdsMode(enum):
    DCLICK = 4
    HOLDING = 2
    MIXING = 3
    SCLICK = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class TurnMode(enum):
    DISTANCE = 2
    FIX = 1
    SPEED = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class UIVersion(enum):
    Version_1 = 1
    Version_2 = 2
    Version_3 = 3
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

UI_GENDER_ALL = 2
UNIT_ID_BASE = 76
UNIT_ID_CUSTOMIZE_FEMALE = 216
UNIT_ID_CUSTOMIZE_MALE = 215
UNIT_STATE_BE_EXECUTED = 'BeExecuted'
UNIT_STATE_BLAST_BOMB = 'BlastBomb'
UNIT_STATE_BLEACH_SPRINT = 'Bleach_Sprint'
UNIT_STATE_CLIMB = 'Climb'
UNIT_STATE_CLIMB_LADDER = 'ClimbLadder'
UNIT_STATE_CLIMB_WALL = 'ClimbWall'
UNIT_STATE_CLOSE_PARACHUTE = 'CloseParachute'
UNIT_STATE_CROSS = 'Cross'
UNIT_STATE_CROUCH = 'Crouch'
UNIT_STATE_DANCING_CURE = 'DancingCure'
UNIT_STATE_DEAD = 'Dead'
UNIT_STATE_DRIVE_VEHICLE = 'DriveVehicle'
UNIT_STATE_DROPWEAPON = 'DropWeapon'
UNIT_STATE_DUAL_FIRE = 'DualFire'
UNIT_STATE_EMOTE = 'Emote'
UNIT_STATE_ENTER_PRONE = 'EnterProne'
UNIT_STATE_EXECUTION = 'Execution'
UNIT_STATE_EXIT_PRONE = 'ExitProne'
UNIT_STATE_FIRE = 'Fire'
UNIT_STATE_FLY = 'Fly'
UNIT_STATE_FREEFALL = 'FreeFall'
UNIT_STATE_IDLE = 'Idle'
UNIT_STATE_JOG = 'Jog'
UNIT_STATE_JUMP = 'Jump'
UNIT_STATE_KICK_UP = 'KickUp'
UNIT_STATE_KNOCK_DOWN = 'KnockDown'
UNIT_STATE_LANDGROUND = 'LandGround'
UNIT_STATE_LEFT_HAND_SPECIAL_WEAPON = 'LeftHandSpecialWeapon'
UNIT_STATE_ON_AIRCRAFT = 'OnAircraft'
UNIT_STATE_ON_VEHICLE = 'OnVehicle'
UNIT_STATE_OPEN_FIRE_FREEFALL = 'FreeFallOpenFire'
UNIT_STATE_OPEN_PARACHUTE = 'OpenParachute'
UNIT_STATE_PANPAN = 'PanPanState'
UNIT_STATE_PARACHUTE = 'Parachute'
UNIT_STATE_PASSIVEFLY = 'PassiveFly'
UNIT_STATE_PICKUP = 'PickUp'
UNIT_STATE_PRONE = 'Prone'
UNIT_STATE_RAISELEFTHANDWEAPON = 'RaiseLeftHandWeapon'
UNIT_STATE_RAISEWEAPON = 'RaiseWeapon'
UNIT_STATE_RECHAMBER = 'Rechamber'
UNIT_STATE_RELOAD = 'Reload'
UNIT_STATE_RESCUE = 'RescueOther'
UNIT_STATE_SAMURAI_SPRINT = 'SamuraiSprint'
UNIT_STATE_SLIDE = 'Slide'
UNIT_STATE_SPELL = 'Spell'
UNIT_STATE_SPIKE_TRANSFER = 'SpikeTransfer'
UNIT_STATE_SPRINT = 'Sprint'
UNIT_STATE_STAND = 'Stand'
UNIT_STATE_STROP = 'Strop'
UNIT_STATE_SUPERSPRINT = 'SuperSprint'
UNIT_STATE_SWIM = 'Swim'
UNIT_STATE_THRUSTER_PACK = 'ThrusterPack'
UNIT_STATE_WALK = 'Walk'
UPLOAD_HALL_MAIN_WINDOW_STATUS_PROBABILITY = 50
UPLOAD_HALL_MAIN_WINDOW_WRONG_LEVEL_STATUS_PROBABILITY = 100
USE_COMBAT_ITEM_CLIENT_ENTITY = True
USE_NORMAL_GAUSSIAN_BLUR = True
USE_PANPAN_MODE_KEY = 0
USE_PANPAN_MODE_RELOAD = 1
class UseItemMode(enum):
    ATTACK_DOWN = 3
    ATTACK_UP = 4
    BACKPACK = 7
    CANCEL_DOWN = 5
    CANCEL_UP = 6
    ITEM_DOWN = 1
    ITEM_UP = 2
    SECOND_SPELL_CANCEL_DOWN = 10
    SECOND_SPELL_CANCEL_UP = 11
    SECOND_SPELL_DOWN = 8
    SECOND_SPELL_UP = 9
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

VOICE_OPEN_REASON_IG = 3
VOICE_OPEN_REASON_PACKAGE = 1
VOICE_OPEN_REASON_SKIN = 2
VOICE_PACKAGE_OPEN = True
WANSTER_FP_URL = 'https://newspike-replay.fp.ps.easebar.com/file/'
WAREHOUSE_MODEL_YAW = 2.269
WEAPON_DIY_NAME = '武器diy'
WEAPON_PARTS_MAX_COUNT = 8
class WindowDlcType(enum):
    CLAN = 4
    COLLECTION = 35
    GACHA = 27
    MALL = None
    NEW_PLAYER = 8
    RANK = 30
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

class WorldFieldType(enum):
    Gas = 1
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

ZERO_HERO_ID = 113
ZOMBIE_EXECUTION_ITEM_ID = 6050000180
ZOMBIE_FPS_MOVE_GRAPH = 'FPS/Hand/fps_zombie_moveActions.graph'
ZOMBIE_LEGEND_WEAPON_EFFECT_ID = 400
ZOMBIE_TPS_IDLE_GRAPH = 'TPS/Locomotion/zombie_tps_idle.graph'
ZOMBIE_TPS_IDLE_GRAPH_1 = 'TPS/Locomotion/zombie_tps_idle_1.graph'
ZOMBIE_TPS_IDLE_GRAPH_2 = 'TPS/Locomotion/zombie_tps_idle_2.graph'
_ = 'SystemMsgNode'
__file__ = 'D:\\Steam\\steamapps\\common\\BLOODSTRIKE\\Package\\Script\\Python/gclient/cconst.py'
__name__ = 'gclient.cconst'
__package__ = 'gclient'
_reload_all = True
csb_path = 'UIScript/node_chat_message.csb'
default_panpan_item_id = 4130000010
end = 200099
class enum(object):
    def add_string(name, value): ...
    def from_string(name): ...
    name_to_values = None
    def to_string(value): ...
    def to_values(): ...
    value_to_names = None
    def values(): ...

fantibaoxiajia_time = 1760457600
room_free_time = 1759113600
start = 200001
tab_id = 1
toplogo_enemy_show_ease_time = 0.3
toplogo_max_friend_opaticy = 255
toplogo_min_friend_opaticy = 100
toplogo_opaticy_delta = 5
def warehouse_quality_color2str(quality): ...

