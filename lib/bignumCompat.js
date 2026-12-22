'use strict';

/**
 * Pure-JS BigInt drop-in replacement for the legacy native `bignum` module.
 * Implements the subset of the `bignum` API used by node-stratum-pool and NOMP.
 */

function toBigInt(value, base) {
    if (value instanceof BignumCompat) {
        return value._v;
    }
    if (typeof value === 'bigint') {
        return value;
    }
    if (typeof value === 'number') {
        if (!Number.isFinite(value)) {
            throw new RangeError('bignum: non-finite number ' + value);
        }
        return BigInt(Math.trunc(value));
    }
    if (Buffer.isBuffer(value)) {
        return BignumCompat.fromBuffer(value)._v;
    }
    if (typeof value === 'string') {
        var s = value.trim();
        if (s.length === 0) {
            return 0n;
        }
        var neg = false;
        if (s[0] === '-') {
            neg = true;
            s = s.slice(1).trim();
        } else if (s[0] === '+') {
            s = s.slice(1).trim();
        }
        var v;
        if (base === 16 || /^0[xX]/.test(s)) {
            var hex = s.replace(/^0[xX]/, '');
            if (hex.length === 0) {
                return 0n;
            }
            v = BigInt('0x' + hex);
        } else if (base === 2 || /^0[bB]/.test(s)) {
            var bin = s.replace(/^0[bB]/, '');
            if (bin.length === 0) {
                return 0n;
            }
            v = BigInt('0b' + bin);
        } else if (base === 8 || /^0[oO]/.test(s)) {
            var oct = s.replace(/^0[oO]/, '');
            if (oct.length === 0) {
                return 0n;
            }
            v = BigInt('0o' + oct);
        } else if (base && base !== 10) {
            v = parseBase(s, base);
        } else {
            v = BigInt(s);
        }
        return neg ? -v : v;
    }
    throw new TypeError('bignum: unsupported value type ' + typeof value);
}

function parseBase(str, base) {
    var digits = '0123456789abcdefghijklmnopqrstuvwxyz';
    var b = BigInt(base);
    var acc = 0n;
    var lower = str.toLowerCase();
    for (var i = 0; i < lower.length; i++) {
        var d = digits.indexOf(lower[i]);
        if (d < 0 || d >= base) {
            throw new SyntaxError('bignum: invalid digit "' + str[i] + '" for base ' + base);
        }
        acc = acc * b + BigInt(d);
    }
    return acc;
}

function BignumCompat(value, base) {
    if (!(this instanceof BignumCompat)) {
        return new BignumCompat(value, base);
    }
    this._v = toBigInt(value, base);
}

BignumCompat.fromBuffer = function (buf, opts) {
    if (!Buffer.isBuffer(buf)) {
        buf = Buffer.from(buf);
    }
    if (buf.length === 0) {
        return new BignumCompat(0n);
    }
    opts = opts || {};
    var endian = opts.endian || 'big';
    var size = opts.size;

    var work = buf;
    if (typeof size === 'number' && size > 0 && buf.length !== size) {
        if (buf.length < size) {
            var padded = Buffer.alloc(size);
            if (endian === 'little') {
                buf.copy(padded, 0);
            } else {
                buf.copy(padded, size - buf.length);
            }
            work = padded;
        } else if (endian === 'little') {
            work = buf.subarray(0, size);
        } else {
            work = buf.subarray(buf.length - size);
        }
    }

    var be;
    if (endian === 'little') {
        be = Buffer.from(work);
        be.reverse();
    } else {
        be = work;
    }

    var hex = be.toString('hex');
    if (hex.length === 0) {
        return new BignumCompat(0n);
    }
    return new BignumCompat(BigInt('0x' + hex));
};

BignumCompat.prototype.toBuffer = function (opts) {
    opts = opts || {};
    var endian = opts.endian || 'big';
    var size = opts.size;

    var v = this._v;
    if (v < 0n) {
        throw new RangeError('bignum.toBuffer: negative values are not supported');
    }

    var hex = v.toString(16);
    if (hex.length % 2 !== 0) {
        hex = '0' + hex;
    }
    var buf = Buffer.from(hex, 'hex');

    if (typeof size === 'number' && size > 0) {
        if (buf.length > size) {
            throw new RangeError('bignum.toBuffer: value exceeds size ' + size);
        }
        if (buf.length < size) {
            var padded = Buffer.alloc(size);
            buf.copy(padded, size - buf.length);
            buf = padded;
        }
    }

    if (endian === 'little') {
        var le = Buffer.from(buf);
        le.reverse();
        return le;
    }
    return buf;
};

BignumCompat.prototype.toNumber = function () {
    return Number(this._v);
};

BignumCompat.prototype.toString = function (radix) {
    return this._v.toString(radix || 10);
};

BignumCompat.prototype.valueOf = function () {
    return this.toNumber();
};

BignumCompat.prototype.ge = function (other) { return this._v >= toBigInt(other); };
BignumCompat.prototype.gt = function (other) { return this._v > toBigInt(other); };
BignumCompat.prototype.le = function (other) { return this._v <= toBigInt(other); };
BignumCompat.prototype.lt = function (other) { return this._v < toBigInt(other); };
BignumCompat.prototype.eq = function (other) { return this._v === toBigInt(other); };

BignumCompat.prototype.add = function (other) { return new BignumCompat(this._v + toBigInt(other)); };
BignumCompat.prototype.sub = function (other) { return new BignumCompat(this._v - toBigInt(other)); };
BignumCompat.prototype.mul = function (other) { return new BignumCompat(this._v * toBigInt(other)); };
BignumCompat.prototype.div = function (other) { return new BignumCompat(this._v / toBigInt(other)); };
BignumCompat.prototype.mod = function (other) { return new BignumCompat(this._v % toBigInt(other)); };
BignumCompat.prototype.pow = function (other) {
    var exp = toBigInt(other);
    if (exp < 0n) {
        throw new RangeError('bignum.pow: negative exponent');
    }
    return new BignumCompat(this._v ** exp);
};
BignumCompat.prototype.shiftRight = function (bits) {
    return new BignumCompat(this._v >> toBigInt(bits));
};
BignumCompat.prototype.shiftLeft = function (bits) {
    return new BignumCompat(this._v << toBigInt(bits));
};
BignumCompat.prototype.neg = function () { return new BignumCompat(-this._v); };
BignumCompat.prototype.abs = function () { return new BignumCompat(this._v < 0n ? -this._v : this._v); };
BignumCompat.prototype.bitLength = function () {
    var v = this._v < 0n ? -this._v : this._v;
    if (v === 0n) return 0;
    return v.toString(2).length;
};

BignumCompat.isBigNum = function (x) {
    return x instanceof BignumCompat;
};

module.exports = BignumCompat;
