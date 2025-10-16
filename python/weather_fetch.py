
#!/usr/bin/env python3
import argparse, sys, json, urllib.request, urllib.parse

def get_coords(city, api):
    url = "http://api.openweathermap.org/geo/1.0/direct?" + urllib.parse.urlencode({
        "q": city, "limit": 1, "appid": api
    })
    with urllib.request.urlopen(url) as r:
        data = json.load(r)
        if not data:
            raise RuntimeError("Cidade não encontrada")
        return data[0]["lat"], data[0]["lon"]

def get_rain_prob(lat, lon, api):
    url = "https://api.openweathermap.org/data/3.0/onecall?" + urllib.parse.urlencode({
        "lat": lat, "lon": lon, "exclude": "minutely,daily,alerts",
        "appid": api, "units": "metric", "lang": "pt_br"
    })
    try:
        with urllib.request.urlopen(url) as r:
            one = json.load(r)
            probs = [h.get("pop", 0.0) for h in one.get("hourly", [])[:6]]
            return max(probs) if probs else 0.0
    except Exception:
        url2 = "http://api.openweathermap.org/data/2.5/forecast?" + urllib.parse.urlencode({
            "lat": lat, "lon": lon, "appid": api, "units": "metric", "cnt": 4
        })
        with urllib.request.urlopen(url2) as r2:
            f = json.load(r2)
            probs = []
            for it in f.get("list", []):
                if "rain" in it and "3h" in it["rain"]:
                    probs.append(min(1.0, it["rain"]["3h"]/5.0))
            return max(probs) if probs else 0.0

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--city", default="Barueri,BR")
    p.add_argument("--api", required=True)
    p.add_argument("--outfile")
    args = p.parse_args()

    lat, lon = get_coords(args.city, args.api)
    rp = get_rain_prob(lat, lon, args.api)
    cmd = f"RAIN={rp:.2f}"
    print(cmd)
    if args.outfile:
        with open(args.outfile, "w") as f:
            f.write(cmd+"\n")