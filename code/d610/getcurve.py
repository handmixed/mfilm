"""Makes acr3.txt: Camera Raw's default tone curve (from Adobe's DNG SDK), read out of RawTherapee's source.
It is not kept in this repository. Only genxmp.py needs it."""
import re, urllib.request
from pathlib import Path
URL = 'https://raw.githubusercontent.com/RawTherapee/RawTherapee/5.11/rtengine/dcp.cc'
s = urllib.request.urlopen(URL).read().decode()
v = re.findall(r'([0-9.]+)f', re.search(r'adobe_camera_raw_default_curve\[\] = \{(.*?)\}', s, re.S).group(1))
Path(__file__).with_name('acr3.txt').write_text('\n'.join(v) + '\n'); print(len(v), 'values')
