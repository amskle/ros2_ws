from setuptools import find_packages
from setuptools import setup

setup(
    name='system_monitor',
    version='1.0.0',
    packages=find_packages(
        include=('system_monitor', 'system_monitor.*')),
)
