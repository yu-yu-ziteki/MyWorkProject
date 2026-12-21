Texture2D g_sceneTex : register(t0);
SamplerState g_sampler : register(s0);

struct VS_OUT
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

// 頂点バッファなしで画面全体を覆う三角形を1枚生成
VS_OUT VS(uint id : SV_VertexID)
{
    VS_OUT outData;
    float2 uv = float2((id << 1) & 2, id & 2);
    outData.uv = uv;
    outData.pos = float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, 0.0f, 1.0f);
    return outData;
}

float4 PS(VS_OUT inData) : SV_Target
{
    float2 uv = inData.uv;
    float3 sceneColor = g_sceneTex.Sample(g_sampler, uv).rgb;

    // 1ピクセル分のUVサイズを取得
    float2 texSize;
    g_sceneTex.GetDimensions(texSize.x, texSize.y);
    float2 texel = 1.0f / texSize;

    //簡易ブルーム（しきい値より明るい場所だけ周囲に滲ませる）
    float3 bloom = float3(0, 0, 0);
    float threshold = 0.8f; // これより明るい所が光る
    float radius = 3.0f; // 光のにじみ幅

    static const float2 dirs[8] =
    {
        float2(1, 0), float2(-1, 0), float2(0, 1), float2(0, -1),
        float2(1, 1), float2(-1, 1), float2(1, -1), float2(-1, -1)
    };
    for (int i = 0; i < 8; i++)
    {
        // 近距離
        float3 c1 = g_sceneTex.Sample(g_sampler, uv + dirs[i] * texel * radius).rgb;
        float b1 = max(c1.r, max(c1.g, c1.b));
        if (b1 > threshold)
            bloom += c1 * (b1 - threshold);

        // 少し遠距離（オーラを柔らかくする）
        float3 c2 = g_sceneTex.Sample(g_sampler, uv + dirs[i] * texel * radius * 2.5f).rgb;
        float b2 = max(c2.r, max(c2.g, c2.b));
        if (b2 > threshold)
            bloom += c2 * (b2 - threshold) * 0.5f;
    }
    bloom /= 8.0f;

    float3 col = sceneColor + bloom * 0.8f;

    //軽くビネット（周辺減光）
    float dist = length(uv - float2(0.5f, 0.5f));
    col *= saturate(1.0f - dist * 0.6f);

    // 必ずアルファ1.0で上書き出力する
    return float4(col, 1.0f);
}