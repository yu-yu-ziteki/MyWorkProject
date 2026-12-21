//───────────────────────────────────────
 // テクスチャ＆サンプラーデータのグローバル変数定義
//───────────────────────────────────────
Texture2D		g_texture: register(t0);	//テクスチャー
SamplerState	g_sampler : register(s0);	//サンプラー

//───────────────────────────────────────
 // コンスタントバッファ
// DirectX 側から送信されてくる、ポリゴン頂点以外の諸情報の定義
//───────────────────────────────────────
#define MAX_POINT_LIGHT 16

struct PointLight
{
    float4 pos;
    float4 color;
    float range;
    float3 padding;
};
cbuffer global
{
	float4x4	g_matWVP;			// ワールド・ビュー・プロジェクションの合成行列
	float4x4	g_matNormalTrans;	// 法線の変換行列（回転行列と拡大の逆行列）
	float4x4	g_matWorld;			// ワールド変換行列
	float4		g_vecLightDir;		// ライトの方向ベクトル
	float4		g_vecDiffuse;		// ディフューズカラー（マテリアルの色）
	float4		g_vecAmbient;		// アンビエントカラー（影の色）
	float4		g_vecSpeculer;		// スペキュラーカラー（ハイライトの色）
	float4		g_vecCameraPosition;// 視点（カメラの位置）
	float		g_shuniness;		// ハイライトの強さ（テカリ具合）
	bool		g_isTexture;		// テクスチャ貼ってあるかどうか
	
    PointLight g_pointLights[MAX_POINT_LIGHT];
    int g_pointLightCount;
    float3 g_countPadding;
    float4 g_emissive; // 自己発光の色
};

//───────────────────────────────────────
// 頂点シェーダー出力＆ピクセルシェーダー入力データ構造体
//───────────────────────────────────────
struct VS_OUT
{
	float4 pos		: SV_POSITION;	//位置
	float4 normal	: TEXCOORD2;		//法線
	float2 uv		: TEXCOORD0;		//UV座標
	float4 eye		: TEXCOORD1;		//視線
    float4 worldPos : TEXCOORD3;    //ワールド座標をPSへ渡す
};

//───────────────────────────────────────
// 頂点シェーダ
//───────────────────────────────────────
VS_OUT VS(float4 pos : POSITION, float4 Normal : NORMAL, float2 Uv : TEXCOORD)
{
	//ピクセルシェーダーへ渡す情報
	VS_OUT outData;

	//ローカル座標に、ワールド・ビュー・プロジェクション行列をかけて
	//スクリーン座標に変換し、ピクセルシェーダーへ
	outData.pos = mul(pos, g_matWVP);		

	//法線の変形
	Normal.w = 0;					//4次元目は使わないので0
	Normal = mul(Normal, g_matNormalTrans);		//オブジェクトが変形すれば法線も変形
	outData.normal = Normal;		//これをピクセルシェーダーへ

	//視線ベクトル（ハイライトの計算に必要)
	float4 worldPos = mul(pos, g_matWorld);					//ローカル座標にワールド行列をかけてワールド座標へ
	outData.eye = normalize(g_vecCameraPosition - worldPos);	//視点から頂点位置を引き算し視線を求めてピクセルシェーダーへ
    outData.worldPos = worldPos;

	//UV「座標
	outData.uv = Uv;	//そのままピクセルシェーダーへ


	//まとめて出力
	return outData;
}

//───────────────────────────────────────
// ピクセルシェーダ
//───────────────────────────────────────
float4 PS(VS_OUT inData) : SV_Target
{
   // return float4(1,0,0,1);  //確認用
	//ライトの向き
	float4 lightDir = g_vecLightDir;	//グルーバル変数は変更できないので、いったんローカル変数へ
	lightDir = normalize(lightDir);	//向きだけが必要なので正規化

	//法線はピクセルシェーダーに持ってきた時点で補完され長さが変わっている
	//正規化しておかないと面の明るさがおかしくなる
	inData.normal = normalize(inData.normal);

	//拡散反射光（ディフューズ）
	//法線と光のベクトルの内積が、そこの明るさになる
	float4 shade = saturate(dot(inData.normal, -lightDir));
	shade.a = 1;	//暗いところが透明になるので、強制的にアルファは1

	float4 diffuse;
	//テクスチャ有無
	if (g_isTexture == true)
	{
		//テクスチャの色
		diffuse = g_texture.Sample(g_sampler, inData.uv);
	}
	else
	{
		//マテリアルの色
		diffuse = g_vecDiffuse;
	}

	//環境光（アンビエント）
	//これはMaya側で指定し、グローバル変数で受け取ったものをそのまま
	float4 ambient = g_vecAmbient;

	//鏡面反射光（スペキュラー）
	float4 speculer = float4(0, 0, 0, 0);	//とりあえずハイライトは無しにしておいて…
	if (g_vecSpeculer.a != 0)	//スペキュラーの情報があれば
	{
		float4 R = reflect(lightDir, inData.normal);			//正反射ベクトル
		speculer = pow(saturate(dot(R, inData.eye)), g_shuniness) * g_vecSpeculer;	//ハイライトを求める
	}

	//ポイントライトの計算
	//ピクセルからライトへ向かうベクトルと距離を求める
 //   float3 toLight = g_pointLightPos.xyz - inData.worldPos.xyz;
 //   float dist = length(toLight);	//ライトまでの距離
 //   float3 pLightDir = normalize(toLight); //ライトへの向き(長さ1)
	
	////距離による減衰(近ければ1.0、rangne以上離れると0.0)
 //   float attenuation = saturate(1.0 - dist / g_pointLightRange);
 //   attenuation = attenuation * attenuation;
	
	////面の向きと野菜遺跡で光の当たり具合を計算
 //   float pShade = saturate(dot(inData.normal.xyz, pLightDir));
	
	////最終的な寄与色
 //   float4 pointLight = diffuse * g_pointLightColor * pShade * attenuation;
	
    float4 totalPointLight = float4(0, 0, 0, 0);
    for (int i = 0; i < g_pointLightCount; i++)
    {
        float3 toLight = g_pointLights[i].pos.xyz - inData.worldPos.xyz;
        float dist = length(toLight);
        float3 pLightDir = normalize(toLight);
		
        float attenuation = saturate(1.0 - dist / g_pointLights[i].range);
        attenuation = attenuation * attenuation;
        float pShade = saturate(dot(inData.normal.xyz, pLightDir));
        totalPointLight += diffuse * g_pointLights[i].color * pShade * attenuation;
    }
	//最終的な色
	//return diffuse * shade + diffuse * ambient + speculer;
   float4 color = diffuse * shade + diffuse * ambient + speculer + totalPointLight;
    color.rgb += g_emissive.rgb; // 自己発光の色を加算
    color.a = 1.0f;
    return color;
	//		太陽光の明暗    +     影の底上げ    + ハイライト + ポイントライト
}