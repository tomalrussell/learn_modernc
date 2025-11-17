#!/usr/bin/env python

from setuptools import setup, Extension

setup(
name = "logistic",
version = "1.0",
ext_modules = [Extension("logistic", ["module.c"])]
)
