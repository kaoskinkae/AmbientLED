"""Run after adding a signed appcast item and its translations to notes.json."""
from pathlib import Path
from html import escape
import json,re
import xml.etree.ElementTree as ET

ROOT=Path(__file__).resolve().parent.parent
LANGS=['en','es','fr','de','it','pt','ru','zh-Hans']
S='{http://www.andymatuschak.org/xml-namespaces/sparkle}'
STYLE='<meta charset="utf-8"><meta name="color-scheme" content="light dark"><style>body{font:13px -apple-system;margin:10px;line-height:1.4}h3{margin:0 0 8px;font-size:15px}ul{padding-left:26px;margin:0 0 18px}</style>'

def render(data,lang,version):
    parts=[f'<html lang="{lang}"><head>{STYLE}</head><body>']
    key=lambda v:tuple(map(int,v.split('.')))
    for v in sorted(set(data)-{'heading'},key=key,reverse=True):
        if key(v)>key(version):continue
        parts.append(f'<h3>{escape(data["heading"][0][lang])} AmbientLED {v}</h3><ul>')
        for row in data[v]:
            if not row[lang].strip():raise ValueError(v+' '+lang)
            parts.append('<li>'+escape(row[lang])+'</li>')
        parts.append('</ul>')
    return ''.join(parts)+'</body></html>'

def update(xml,data):
    if 'sparkle:signature' in xml or 'sparkle:releaseNotesLink' in xml:
        raise ValueError('Check feed signatures and external notes before editing')
    def item(match):
        block=match.group()
        version=re.search(r'<sparkle:shortVersionString>([^<]+)<',block)[1]
        if version not in data:raise ValueError('Missing notes for '+version)
        block=re.sub(r'<description(?:\s[^>]*)?>.*?</description>\s*','',block,flags=re.S)
        notes=''.join(f'<description xml:lang="{lang}"><![CDATA[{render(data,lang,version)}]]></description>\n' for lang in LANGS)
        return block.replace('<enclosure ',notes+'<enclosure ',1)
    result=re.sub(r'<item>.*?</item>',item,xml,flags=re.S)
    orig=ET.fromstring(xml).findall('./channel/item')
    items=ET.fromstring(result).findall('./channel/item')
    if not orig or len(orig)!=len(items):raise ValueError('Unexpected feed')
    for old,new in zip(orig,items):
        if old.find('enclosure').attrib!=new.find('enclosure').attrib:raise ValueError('Package changed')
        if len(new.findall('description'))!=len(LANGS):raise ValueError('Missing descriptions')
    return result

if __name__=='__main__':
    path=ROOT/'appcast.xml'
    data=json.loads((ROOT/'Tools/notes.json').read_text())
    path.write_text(update(path.read_text(),data))
